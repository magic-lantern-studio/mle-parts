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

// The actors of a 3D role: Mle3dModelActor, Mle3dTransformActor, Mle3dPOSActor
// and Mle3dTRSActor. The program is not linked with them. As in a title, an actor is made from its library by
// the name of its class, and its properties are set by their names: with poke()
// in a workprint flavor, and with the setProperty of the class in the runtime
// flavor, where the tables of the title name it.

// Include system header files.
#include <dlfcn.h>
#include <math.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Inventor header files.
#include <Inventor/SbLinear.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoDirectionalLight.h>

// Include Magic Lantern header files.
#include "math/transfrm.h"
#include "math/rotation.h"
#include "math/vector.h"
#include "mle/MleActor.h"
#include "mle/MleIv3dRole.h"
#include "mle/MleSet.h"
#include "mle/3dnodetp.h"
#include "mle/3dtransc.h"
#include "mle/MleDsoLoader.h"
#include "mle/MleDso.h"
#ifdef MLE_DIGITAL_WORKPRINT
#include "mle/MleActorClass.h"
#include "mle/DwpInput.h"
#include "mle/DwpItem.h"
#include "mle/DwpFinder.h"
#include "mle/DwpActor.h"
#include "mle/DwpActorDef.h"
#include "mle/DwpProperty.h"
#include "mle/DwpPropertyDef.h"
#include "mle/DwpDatatype.h"
#include "mle/DwpDataUnion.h"
#endif

#include "fixtures.h"

// The loader of mlLoadDSO.
extern MleDSOLoader g_loader;

namespace {

const float kTolerance = 1e-4f;

char *g_actorsPath[] = { (char *)PARTS_LIB_DIR "/", NULL };

MlVector3 vec(float x, float y, float z)
{
    return MlVector3(ML_SCALAR(x), ML_SCALAR(y), ML_SCALAR(z));
}

// Some of the actors schedule a function, so they need the title elements.
class ActorTest : public DirectorTest
{
  protected:
    std::string m_class;
    MleActor *m_actor;
    Mle3dRole *m_role;
#ifdef MLE_DIGITAL_WORKPRINT
    // The values stay until the actor is deleted, as the workprint of a title
    // does: the actor keeps the name of a media reference, and not a copy.
    std::list<MleDwpDataUnion> m_values;
#else
    void *m_library;
#endif

    ActorTest(const char *actorClass) : m_class(actorClass), m_actor(NULL), m_role(NULL) {}

    virtual void SetUp()
    {
        DirectorTest::SetUp();
        MleSet::g_currentSet = NULL;
        g_loader.setSearchList(g_actorsPath);
#ifdef MLE_DIGITAL_WORKPRINT
        ASSERT_EQ(0, mlLoadDSO(m_class.c_str()));
        ASSERT_NE(nullptr, MleActorClass::find(m_class.c_str()));
        m_actor = MleActorClass::find(m_class.c_str())->createInstance();
#else
        m_library = dlopen(partsLibraryPath(m_class.c_str()).c_str(), RTLD_LAZY);
        ASSERT_NE(nullptr, m_library) << dlerror();
        std::string creator = "_mlCreate" + m_class;
        creator = "_Z" + std::to_string(creator.size()) + creator + "v";
        MleActor *(*create)(void) = (MleActor *(*)(void))dlsym(m_library, creator.c_str());
        ASSERT_NE(nullptr, create) << creator;
        m_actor = create();
#endif
        ASSERT_NE(nullptr, m_actor);
        m_role = new Mle3dRole(m_actor);
    }

    virtual void TearDown()
    {
        delete m_role;
        delete m_actor;
        g_loader.setSearchList(NULL);
        DirectorTest::TearDown();
    }

    /** Sets a property by its name, as the loader of a title does. */
    template <class T>
    void set(const char *name, T value)
    {
#ifdef MLE_DIGITAL_WORKPRINT
        const MleActorMember *member = MleActorClass::find(m_class.c_str())->findMember(name);
        ASSERT_NE(nullptr, member) << name << " is not registered";
        m_values.emplace_back();
        MleDwpDataUnion &data = m_values.back();
        member->getType()->set(&data, &value);
        EXPECT_EQ(0, m_actor->poke(name, &data)) << name;
#else
        std::string setter = "_ZN" + std::to_string(m_class.size()) + m_class +
            "11setPropertyEP9MleObjectPKcPh";
        void (*setProperty)(MleObject *, const char *, unsigned char *) =
            (void (*)(MleObject *, const char *, unsigned char *))dlsym(m_library, setter.c_str());
        ASSERT_NE(nullptr, setProperty) << "the class has no setProperty";
        setProperty(m_actor, name, (unsigned char *)&value);
#endif
    }

    SoTransform *node() const { return (SoTransform *)m_role->getRoot()->getChild(0); }

    void expectTransform(const SbVec3f &translation, const SbRotation &rotation,
        const SbVec3f &scale) const
    {
        SbVec3f t = node()->translation.getValue(), s = node()->scaleFactor.getValue();
        EXPECT_TRUE(t.equals(translation, kTolerance)) << t[0] << " " << t[1] << " " << t[2];
        EXPECT_TRUE(s.equals(scale, kTolerance)) << s[0] << " " << s[1] << " " << s[2];
        EXPECT_TRUE(node()->rotation.getValue().equals(rotation, kTolerance));
    }

#ifdef MLE_DIGITAL_WORKPRINT
    /** Reads an installed workprint of the actors. The caller deletes it. */
    MleDwpItem *readWorkprint(const char *extension) const
    {
        setenv("MLE_WORKPRINTS", (std::string(getenv("MLE_ROOT")) + "/include").c_str(), 1);
        std::string path = std::string(getenv("MLE_ROOT")) +
            "/include/Parts/actors/workprints/" + m_class + extension;
        MleDwpInput in;
        if (in.openFile((char *)path.c_str()) != 0)
            return NULL;
        return MleDwpItem::readAll(&in);
    }

    /** The properties that the class registers are those of its workprint. */
    void expectTheWorkprintHasTheRegisteredProperties() const
    {
        MleDwpItem *top = readWorkprint(".wpd");
        ASSERT_NE(nullptr, top);
        MleDwpFinder def(MleDwpActorDef::typeId, m_class.c_str(), 0);
        ASSERT_NE(nullptr, def.find(top));

        std::map<std::string, std::string> defined, registered;
        MleDwpFinder finder(MleDwpPropertyDef::typeId, NULL, 1);
        finder.find(top);
        for (int i = 0; i < finder.getNumItems(); i++)
        {
            MleDwpPropertyDef *property = (MleDwpPropertyDef *)finder.getItems()[i];
            defined[property->getName()] = property->getType();
        }
        MleActorMemberIter iter(MleActorClass::find(m_class.c_str()));
        for (; iter.getName(); iter.next())
            registered[iter.getName()] = iter.getMember()->getType()->getName();
        EXPECT_EQ(defined, registered);
        delete top;
    }

    /** The actor of the example workprint sets its properties on the actor. */
    void loadTheExample()
    {
        MleDwpItem *top = readWorkprint(".wpa");
        ASSERT_NE(nullptr, top);
        // The example includes the definition of the class.
        MleDwpFinder def(MleDwpActorDef::typeId, m_class.c_str(), 0);
        EXPECT_NE(nullptr, def.find(top)) << "the definition is not included";
        MleDwpFinder actor(MleDwpActor::typeId, NULL, 0);
        MleDwpItem *item = actor.find(top);
        ASSERT_NE(nullptr, item);
        EXPECT_STREQ(m_class.c_str(), ((MleDwpActor *)item)->getActorClass());
        for (MleDwpItem *child = item->getFirstChild(); child; child = child->getNext())
            if (child->isa(MleDwpProperty::typeId))
                EXPECT_EQ(0, m_actor->poke(child->getName(), &((MleDwpProperty *)child)->m_data))
                    << child->getName();
        delete top;
    }
#endif /* MLE_DIGITAL_WORKPRINT */
};

const SbRotation kNoRotation(SbVec3f(0, 0, 1), 0);

// Mle3dModelActor.

class ModelActorTest : public ActorTest
{
  protected:
    ModelActorTest() : ActorTest("Mle3dModelActor") {}

    void setTransform()
    {
        set("position", vec(1, 2, 3));
        set("orientation", MlRotation(vec(0, 1, 0), ML_SCALAR(M_PI / 3)));
        set("scale", (MlScalar)ML_SCALAR(2));
    }
};

TEST_F(ModelActorTest, ANewActorDoesNotMoveItsRole)
{
    m_actor->init();
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
    EXPECT_EQ(m_role->getRoot()->getNumChildren(), 1);
}

TEST_F(ModelActorTest, ThePropertiesSetTheTransformOfTheRole)
{
    setTransform();
    m_actor->init();
    expectTransform(SbVec3f(1, 2, 3), SbRotation(SbVec3f(0, 1, 0), M_PI / 3), SbVec3f(2, 2, 2));
}

TEST_F(ModelActorTest, AnActorWithNoRoleDoesNotCrash)
{
    delete m_role;
    m_role = NULL;
    setTransform();
    m_actor->init();
}

#ifdef MLE_DIGITAL_WORKPRINT

// The models come from the test workprint. In the runtime flavor they come from
// a playprint.
class ModelActorMediaTest : public ModelActorTest
{
  protected:
    virtual void SetUp() { ModelActorTest::SetUp(); openTestWorkprint(); }
    virtual void TearDown() { closeTestWorkprint(); ModelActorTest::TearDown(); }

    int children() const { return m_role->getRoot()->getNumChildren(); }
};

TEST_F(ModelActorMediaTest, TheModelIsPutInTheRole)
{
    set<MlMediaRef>("model", (MlMediaRef)"testModel");
    setTransform();
    m_actor->init();
    ASSERT_EQ(children(), 2);
    EXPECT_EQ(((SoSeparator *)m_role->getRoot()->getChild(1))->getNumChildren(), 4);
    expectTransform(SbVec3f(1, 2, 3), SbRotation(SbVec3f(0, 1, 0), M_PI / 3), SbVec3f(2, 2, 2));
}

TEST_F(ModelActorMediaTest, AModelThatIsNotReadLeavesTheRoleEmpty)
{
    set<MlMediaRef>("model", (MlMediaRef)"missingModel");
    m_actor->init();
    EXPECT_EQ(children(), 1);
    set<MlMediaRef>("model", (MlMediaRef)"noSuchModel");
    m_actor->init();
    EXPECT_EQ(children(), 1);
}

TEST_F(ModelActorTest, TheWorkprintHasTheRegisteredProperties)
{
    expectTheWorkprintHasTheRegisteredProperties();
}

TEST_F(ModelActorTest, TheExampleWorkprintLoads)
{
    setTransform();
    loadTheExample();
    m_actor->resolveEdit("position");
    m_actor->resolveEdit("orientation");
    m_actor->resolveEdit("scale");
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

TEST_F(ModelActorTest, ATransformIsSetAndGotThroughTheProperties)
{
    MlTransform transform, got;
    transform.setTranslation(vec(4, 5, 6));
    EXPECT_EQ(0, m_actor->setTransform(transform));
    m_actor->getTransform(got);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++)
            EXPECT_NEAR(mlScalarToFloat(got[i][j]), mlScalarToFloat(transform[i][j]), kTolerance)
                << i << " " << j;
}

#endif /* MLE_DIGITAL_WORKPRINT */

#ifdef MLE_REHEARSAL

TEST_F(ModelActorTest, AnEditChangesOnlyItsProperty)
{
    m_actor->init();
    setTransform();
    m_actor->resolveEdit("position");
    expectTransform(SbVec3f(1, 2, 3), kNoRotation, SbVec3f(1, 1, 1));
    m_actor->resolveEdit("scale");
    expectTransform(SbVec3f(1, 2, 3), kNoRotation, SbVec3f(2, 2, 2));
    m_actor->resolveEdit("orientation");
    expectTransform(SbVec3f(1, 2, 3), SbRotation(SbVec3f(0, 1, 0), M_PI / 3), SbVec3f(2, 2, 2));
}

TEST_F(ModelActorTest, AnEditOfAnUnknownPropertyChangesNothing)
{
    m_actor->init();
    setTransform();
    m_actor->resolveEdit("noSuchProperty");
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

TEST_F(ModelActorTest, AnEditOfNoPropertyChangesTheWholeTransform)
{
    m_actor->init();
    setTransform();
    m_actor->resolveEdit(NULL);
    expectTransform(SbVec3f(1, 2, 3), SbRotation(SbVec3f(0, 1, 0), M_PI / 3), SbVec3f(2, 2, 2));
}

TEST_F(ModelActorMediaTest, AnEditOfTheModelReplacesIt)
{
    set<MlMediaRef>("model", (MlMediaRef)"testModel");
    m_actor->init();
    ASSERT_EQ(children(), 2);
    SoNode *first = m_role->getRoot()->getChild(1);
    m_actor->resolveEdit("model");
    ASSERT_EQ(children(), 2);
    EXPECT_NE(first, m_role->getRoot()->getChild(1));
}

#endif /* MLE_REHEARSAL */

// Mle3dTransformActor.

class TransformActorTest : public ActorTest
{
  protected:
    TransformActorTest() : ActorTest("Mle3dTransformActor") {}

    void setTransform()
    {
        MlTransform transform;
        transform.setTransform(vec(1, 2, 3), MlRotation(vec(0, 0, 1), ML_SCALAR(M_PI / 2)),
            vec(2, 2, 2));
        set("transform", transform);
    }

    void expectTheTransform() const
    {
        expectTransform(SbVec3f(1, 2, 3), SbRotation(SbVec3f(0, 0, 1), M_PI / 2), SbVec3f(2, 2, 2));
    }
};

TEST_F(TransformActorTest, ANewActorDoesNotMoveItsRole)
{
    m_actor->init();
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

TEST_F(TransformActorTest, ThePropertySetsTheTransformOfTheRole)
{
    setTransform();
    m_actor->init();
    expectTheTransform();
}

TEST_F(TransformActorTest, AnActorWithNoRoleDoesNotCrash)
{
    delete m_role;
    m_role = NULL;
    setTransform();
    m_actor->init();
}

#ifdef MLE_DIGITAL_WORKPRINT

TEST_F(TransformActorTest, TheWorkprintHasTheRegisteredProperties)
{
    expectTheWorkprintHasTheRegisteredProperties();
}

TEST_F(TransformActorTest, TheExampleWorkprintLoads)
{
    setTransform();
    loadTheExample();
    m_actor->init();
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

TEST_F(TransformActorTest, ATransformIsSetAndGotThroughTheProperty)
{
    MlTransform transform, got;
    transform.setTranslation(vec(4, 5, 6));
    EXPECT_EQ(0, m_actor->setTransform(transform));
    m_actor->getTransform(got);
    EXPECT_NEAR(mlScalarToFloat(got[3][0]), 4, kTolerance);
    EXPECT_NEAR(mlScalarToFloat(got[3][1]), 5, kTolerance);
    EXPECT_NEAR(mlScalarToFloat(got[3][2]), 6, kTolerance);
}

#endif /* MLE_DIGITAL_WORKPRINT */

#ifdef MLE_REHEARSAL

TEST_F(TransformActorTest, AnEditSetsTheTransform)
{
    m_actor->init();
    setTransform();
    m_actor->resolveEdit("transform");
    expectTheTransform();
}

#endif /* MLE_REHEARSAL */

// Mle3dPOSActor and Mle3dTRSActor: the type of the node, and a transform in
// parts. They are also the parents of other roles.

class NodeActorTest : public ActorTest
{
  protected:
    NodeActorTest(const char *actorClass) : ActorTest(actorClass) {}

    virtual void setTransform() = 0;

#ifdef MLE_DEBUG
    /** Is a function of the actor scheduled? Only a Debug scheduler can tell. */
    bool isScheduled(const void *actor) const
    {
        char tag[32];
        snprintf(tag, sizeof(tag), "%p", actor);
        testing::internal::CaptureStdout();
        m_director->m_theScheduler->dump();
        fflush(stdout);
        return testing::internal::GetCapturedStdout().find(tag) != std::string::npos;
    }
#endif /* MLE_DEBUG */

    /** Each type makes its node, and the last one leaves a transform only. */
    void expectTheNodeTypeSetsTheNode()
    {
        SoSeparator *root = m_role->getRoot();
        setTransform();
        set("nodeType", (int)Mle3dNodeTypeProperty::CAMERA);
        m_actor->init();
        ASSERT_EQ(root, m_role->getRoot());
        ASSERT_EQ(root->getNumChildren(), 2);
        EXPECT_TRUE(root->getChild(1)->isOfType(SoPerspectiveCamera::getClassTypeId()));
        set("nodeType", (int)Mle3dNodeTypeProperty::LIGHT);
        m_actor->init();
        ASSERT_EQ(root->getNumChildren(), 2);
        EXPECT_TRUE(root->getChild(1)->isOfType(SoDirectionalLight::getClassTypeId()));
        set("nodeType", (int)Mle3dNodeTypeProperty::TRANSFORM);
        m_actor->init();
        EXPECT_EQ(root->getNumChildren(), 1);
    }
};

class POSActorTest : public NodeActorTest
{
  protected:
    POSActorTest() : NodeActorTest("Mle3dPOSActor") {}

    virtual void setTransform()
    {
        set("position", vec(1, 2, 3));
        set("orientation", MlRotation(vec(0, 1, 0), ML_SCALAR(M_PI / 3)));
        set("scale", (MlScalar)ML_SCALAR(2));
    }

    void expectTheTransform() const
    {
        expectTransform(SbVec3f(1, 2, 3), SbRotation(SbVec3f(0, 1, 0), M_PI / 3), SbVec3f(2, 2, 2));
    }
};

TEST_F(POSActorTest, ANewActorDoesNotMoveItsRole)
{
    m_actor->init();
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

TEST_F(POSActorTest, ThePropertiesSetTheTransformOfTheRole)
{
    setTransform();
    m_actor->init();
    expectTheTransform();
}

TEST_F(POSActorTest, TheNodeTypeSetsTheNodeOfTheRole)
{
    expectTheNodeTypeSetsTheNode();
    expectTheTransform();
}

TEST_F(POSActorTest, ARoleAttachedToTheRoleStays)
{
    MleActor childActor;
    Mle3dRole *child = new Mle3dRole(&childActor);
    m_role->addChild(child);
    set("nodeType", (int)Mle3dNodeTypeProperty::LIGHT);
    m_actor->init();
    ASSERT_EQ(m_role->getRoot()->getNumChildren(), 3);
    EXPECT_EQ(m_role->getRoot()->getChild(2), child->getRoot());
    delete child;
    EXPECT_EQ(m_role->getRoot()->getNumChildren(), 2);
}

TEST_F(POSActorTest, AnActorWithNoRoleDoesNotCrash)
{
    delete m_role;
    m_role = NULL;
    setTransform();
    m_actor->init();
}

#ifdef MLE_DEBUG
TEST_F(POSActorTest, TheScheduledFunctionEndsWithTheActor)
{
    const void *actor = m_actor;
    EXPECT_FALSE(isScheduled(actor));
    m_actor->init();
    EXPECT_TRUE(isScheduled(actor));
    delete m_role;
    m_role = NULL;
    delete m_actor;
    m_actor = NULL;
    EXPECT_FALSE(isScheduled(actor));
}
#endif /* MLE_DEBUG */

#ifdef MLE_DIGITAL_WORKPRINT

TEST_F(POSActorTest, TheWorkprintHasTheRegisteredProperties)
{
    expectTheWorkprintHasTheRegisteredProperties();
}

TEST_F(POSActorTest, TheExampleWorkprintLoads)
{
    setTransform();
    loadTheExample();
    m_actor->init();
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

#endif /* MLE_DIGITAL_WORKPRINT */

#ifdef MLE_REHEARSAL

TEST_F(POSActorTest, AnEditSetsTheProperties)
{
    m_actor->init();
    setTransform();
    m_actor->resolveEdit(NULL);
    expectTheTransform();
}

#endif /* MLE_REHEARSAL */

// The rotation of Mle3dTRSActor is three angles in degrees, about X, Y and Z. The
// one about Z is applied first, and the one about X last.
class TRSActorTest : public NodeActorTest
{
  protected:
    TRSActorTest() : NodeActorTest("Mle3dTRSActor") {}

    virtual void setTransform()
    {
        set("translation", vec(1, 2, 3));
        set("rotation", vec(90, 0, 90));
        set("scale", vec(1, 2, 4));
    }

    void expectTheTransform() const
    {
        expectTransform(SbVec3f(1, 2, 3),
            SbRotation(SbVec3f(0, 0, 1), M_PI / 2) * SbRotation(SbVec3f(1, 0, 0), M_PI / 2),
            SbVec3f(1, 2, 4));
    }
};

TEST_F(TRSActorTest, ANewActorDoesNotMoveItsRole)
{
    m_actor->init();
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

TEST_F(TRSActorTest, ThePropertiesSetTheTransformOfTheRole)
{
    setTransform();
    m_actor->init();
    expectTheTransform();
}

TEST_F(TRSActorTest, TheNodeTypeSetsTheNodeOfTheRole)
{
    expectTheNodeTypeSetsTheNode();
    expectTheTransform();
}

TEST_F(TRSActorTest, ARoleAttachedToTheRoleStays)
{
    MleActor childActor;
    Mle3dRole *child = new Mle3dRole(&childActor);
    m_role->addChild(child);
    set("nodeType", (int)Mle3dNodeTypeProperty::LIGHT);
    m_actor->init();
    ASSERT_EQ(m_role->getRoot()->getNumChildren(), 3);
    EXPECT_EQ(m_role->getRoot()->getChild(2), child->getRoot());
    delete child;
    EXPECT_EQ(m_role->getRoot()->getNumChildren(), 2);
}

TEST_F(TRSActorTest, AnActorWithNoRoleDoesNotCrash)
{
    delete m_role;
    m_role = NULL;
    setTransform();
    m_actor->init();
}

#ifdef MLE_DEBUG
TEST_F(TRSActorTest, TheScheduledFunctionEndsWithTheActor)
{
    const void *actor = m_actor;
    EXPECT_FALSE(isScheduled(actor));
    m_actor->init();
    EXPECT_TRUE(isScheduled(actor));
    delete m_role;
    m_role = NULL;
    delete m_actor;
    m_actor = NULL;
    EXPECT_FALSE(isScheduled(actor));
}
#endif /* MLE_DEBUG */

#ifdef MLE_DIGITAL_WORKPRINT

TEST_F(TRSActorTest, TheWorkprintHasTheRegisteredProperties)
{
    expectTheWorkprintHasTheRegisteredProperties();
}

TEST_F(TRSActorTest, TheExampleWorkprintLoads)
{
    setTransform();
    loadTheExample();
    m_actor->init();
    expectTransform(SbVec3f(0, 0, 0), kNoRotation, SbVec3f(1, 1, 1));
}

#endif /* MLE_DIGITAL_WORKPRINT */

#ifdef MLE_REHEARSAL

TEST_F(TRSActorTest, AnEditSetsTheProperties)
{
    m_actor->init();
    setTransform();
    m_actor->resolveEdit(NULL);
    expectTheTransform();
}

#endif /* MLE_REHEARSAL */

}  // namespace
