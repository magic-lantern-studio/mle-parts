// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this header file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

// Mle2dSet: the list of its 2D roles, in the order they are drawn (the first
// is drawn first, at the bottom), how they are attached and detached, how
// the set draws them, and in rehearsal how they are picked and reordered.
// The set adds itself to the stage when it is made, so these tests have one.

// Include system header files.
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Magic Lantern header files.
#include "math/scalar.h"
#include "mle/MleActor.h"
#include "mle/MleSet.h"
#include "mle/2drole.h"
#include "mle/imagmref.h"  // before 2dimgd.h, which uses MlMediaRef
#include "mle/2dimgd.h"
#include "mle/iv2dset.h"

#include "fixtures.h"
#include "testmediaref.h"

namespace {

std::string g_drawn;

/** A 2D role with a name, that records that it was drawn. */
class TestRole2d : public Mle2dRole
{
  public:
    TestRole2d(MleActor *actor, const char *name) : Mle2dRole(actor), m_name(name) {}
    virtual void draw(void *) { g_drawn += m_name; }
    const char *name() const { return m_name; }
    Mle2dRoleInterface *next() const { return m_next; }

    void setBox(float x0, float y0, float x1, float y1)
    {
        MlScalar min[2] = { ML_SCALAR(x0), ML_SCALAR(y0) };
        MlScalar max[2] = { ML_SCALAR(x1), ML_SCALAR(y1) };
        setBounds(min, max);
    }

  private:
    const char *m_name;
};

/** A 2D set that shows its first role. */
class TestSet2d : public Mle2dSet
{
  public:
    Mle2dRoleInterface *head() const { return m_headRole; }
};

class Set2dDisplayTest : public StageTest
{
  protected:
    TestSet2d *m_set;

    virtual void SetUp()
    {
        StageTest::SetUp();
        m_set = new TestSet2d;
        // A role is in the set that is current when it is made.
        MleSet::g_currentSet = m_set;
        g_drawn.clear();
    }

    virtual void TearDown()
    {
        delete m_set;
        MleSet::g_currentSet = NULL;
        StageTest::TearDown();
    }

    /** A role of a new actor, not attached. */
    TestRole2d *newRole(const char *name)
    {
        return new TestRole2d(new MleActor, name);
    }

    static void deleteRole(Mle2dRole *role)
    {
        MleActor *actor = role->getActor();
        delete role;
        delete actor;
    }

    /** The names of the roles of the set, in order. */
    std::string order() const
    {
        std::string names;
        for (Mle2dRoleInterface *role = m_set->head(); role != NULL;
             role = ((TestRole2d *)role)->next())
            names += ((TestRole2d *)role)->name();
        return names;
    }
};

TEST_F(Set2dDisplayTest, ANewSetHasTheSizeOfTheStage)
{
    EXPECT_EQ(mlScalarToFloat(m_set->position[0]), 0);
    EXPECT_EQ(mlScalarToFloat(m_set->position[1]), 0);
    EXPECT_EQ(mlScalarToFloat(m_set->size[0]), 640);
    EXPECT_EQ(mlScalarToFloat(m_set->size[1]), 480);
    EXPECT_EQ(order(), "");
}

TEST_F(Set2dDisplayTest, RolesAreAttachedAtTheEndOrAfterAnother)
{
    TestRole2d *a = newRole("a"), *b = newRole("b"), *c = newRole("c");
    m_set->attach(NULL, a);
    m_set->attach(NULL, b);
    EXPECT_EQ(order(), "ab");
    m_set->attach(a, c);
    EXPECT_EQ(order(), "acb");
    m_set->attach(b, newRole("d"));
    EXPECT_EQ(order(), "acbd");
}

TEST_F(Set2dDisplayTest, TheRolesAreDrawnInOrder)
{
    m_set->attach(NULL, newRole("a"));
    m_set->attach(NULL, newRole("b"));
    m_set->attach(NULL, newRole("c"));
    Mle2dSet::render(m_set);
    EXPECT_EQ(g_drawn, "abc");
}

TEST_F(Set2dDisplayTest, ADeletedRoleIsDetached)
{
    TestRole2d *a = newRole("a"), *b = newRole("b"), *c = newRole("c"), *d = newRole("d");
    m_set->attach(NULL, a);
    m_set->attach(NULL, b);
    m_set->attach(NULL, c);
    m_set->attach(NULL, d);
    deleteRole(b);
    EXPECT_EQ(order(), "acd");
    deleteRole(a);
    EXPECT_EQ(order(), "cd");
    deleteRole(d);
    EXPECT_EQ(order(), "c");
    deleteRole(c);
    EXPECT_EQ(order(), "");
}

TEST_F(Set2dDisplayTest, ARoleThatWasNotAttachedIsDeleted)
{
    m_set->attach(NULL, newRole("a"));
    m_set->attach(NULL, newRole("b"));
    deleteRole(newRole("c"));
    EXPECT_EQ(order(), "ab");
}

TEST_F(Set2dDisplayTest, DeletingTheSetDeletesItsRoles)
{
    MleActor *actors[3];
    for (int i = 0; i < 3; i++)
    {
        TestRole2d *role = newRole("r");
        actors[i] = role->getActor();
        m_set->attach(NULL, role);
    }
    delete m_set;
    m_set = NULL;
    for (int i = 0; i < 3; i++)
    {
        EXPECT_EQ(actors[i]->getRole(), nullptr);
        delete actors[i];
    }
}

#if defined(MLE_REHEARSAL)

TEST_F(Set2dDisplayTest, TheBoundsOfTheSetAreThoseOfTheStage)
{
    MlScalar min[3], max[3];
    m_set->getBounds(min, max);
    EXPECT_EQ(mlScalarToFloat(min[0]), 0);
    EXPECT_EQ(mlScalarToFloat(min[1]), 0);
    EXPECT_EQ(mlScalarToFloat(min[2]), -1);
    EXPECT_EQ(mlScalarToFloat(max[0]), 639);
    EXPECT_EQ(mlScalarToFloat(max[1]), 479);
    EXPECT_EQ(mlScalarToFloat(max[2]), 0);
}

// The last role is drawn last, on top: it is picked first.
TEST_F(Set2dDisplayTest, TheTopRoleAtAPointIsPicked)
{
    EXPECT_EQ(m_set->pickRole(10, 10), nullptr);
    TestRole2d *a = newRole("a"), *b = newRole("b");
    a->setBox(0, 0, 100, 100);
    b->setBox(50, 50, 200, 200);
    m_set->attach(NULL, a);
    m_set->attach(NULL, b);
    EXPECT_EQ(m_set->pickRole(10, 10), a);
    EXPECT_EQ(m_set->pickRole(75, 75), b);
    EXPECT_EQ(m_set->pickRole(150, 150), b);
    EXPECT_EQ(m_set->pickRole(300, 300), nullptr);
}

TEST_F(Set2dDisplayTest, ActorsArePushedDownAndPoppedUp)
{
    TestRole2d *a = newRole("a"), *b = newRole("b"), *c = newRole("c"), *d = newRole("d");
    m_set->attach(NULL, a);
    m_set->attach(NULL, b);
    m_set->attach(NULL, c);
    m_set->attach(NULL, d);

    EXPECT_EQ(m_set->pushActor(c->getActor()), 0);
    EXPECT_EQ(order(), "acbd");
    EXPECT_EQ(m_set->pushActor(c->getActor()), 0);
    EXPECT_EQ(order(), "cabd");
    EXPECT_EQ(m_set->pushActor(c->getActor()), -1);
    EXPECT_EQ(order(), "cabd");

    EXPECT_EQ(m_set->popActor(c->getActor()), 0);
    EXPECT_EQ(order(), "acbd");
    EXPECT_EQ(m_set->popActorToTop(a->getActor()), 0);
    EXPECT_EQ(order(), "cbda");
    EXPECT_EQ(m_set->popActor(a->getActor()), -1);
    EXPECT_EQ(m_set->popActorToTop(a->getActor()), -1);

    EXPECT_EQ(m_set->pushActorToBottom(d->getActor()), 0);
    EXPECT_EQ(order(), "dcba");
    EXPECT_EQ(m_set->pushActorToBottom(d->getActor()), -1);
}

// An image role is picked where its image is.
TEST_F(Set2dDisplayTest, AnImageRoleIsPickedWhereItsImageIs)
{
    MleActor *actor = new MleActor;
    Mle2dImgRole *role = new Mle2dImgRole(actor);
    TestMediaRef<MleImageMediaRef> image;
    image.addReference(std::string(PARTS_TEST_MEDIA) + "/image4x3.png");
    role->load(&image);
    MlVector2 position(ML_SCALAR(20), ML_SCALAR(30));
    role->screenLocation(position);
    m_set->attach(NULL, role);

    EXPECT_EQ(m_set->pickRole(21, 31), role);
    EXPECT_EQ(m_set->pickRole(23, 32), role);
    EXPECT_EQ(m_set->pickRole(24, 31), nullptr);
    EXPECT_EQ(m_set->pickRole(19, 31), nullptr);
}

#endif /* MLE_REHEARSAL */

}  // namespace
