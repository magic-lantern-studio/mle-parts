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

// Mle2dImgRole loads an image from a media reference: given the media
// reference (load(MleMediaRef *)), or given its name (load(MlMediaRef)), in
// which case it loads the media reference with mlLoadMediaRef. The role is
// not in a set (the 2D set needs a stage).

// Include system header files.
#include <stdlib.h>
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Magic Lantern header files.
#include "mle/MleActor.h"
#include "mle/MleSet.h"
#include "mle/imagmref.h"
#include "mle/2dimgd.h"
#ifdef MLE_DIGITAL_WORKPRINT
#include "mle/DwpInput.h"
#include "mle/DwpItem.h"
#include "mle/DwpLoad.h"
#include "mle/MleLoad.h"
#ifdef MLE_REHEARSAL
#include "mle/player.h"
#endif
#endif

#include "fixtures.h"
#include "testmediaref.h"

namespace {

/** A role that shows its image data. */
class TestImgRole : public Mle2dImgRole
{
  public:
    TestImgRole(MleActor *actor) : Mle2dImgRole(actor) {}
    const unsigned char *getImageData() const { return imageData; }
};

class ImageRoleTest : public ::testing::Test
{
  protected:
    MleActor *m_actor;
    TestImgRole *m_role;

    virtual void SetUp()
    {
        // The role takes the current set; it is not in one.
        MleSet::g_currentSet = NULL;
        m_actor = new MleActor;
        m_role = new TestImgRole(m_actor);
    }

    virtual void TearDown()
    {
        delete m_role;
        delete m_actor;
    }

    static std::string media(const char *name)
    {
        return std::string(PARTS_TEST_MEDIA) + "/" + name;
    }

    /** Loads the image of the file through a media reference. */
    void load(const std::string &file)
    {
        TestMediaRef<MleImageMediaRef> ref;
        ref.addReference(file);
        m_role->load(&ref);
    }

    void expectBounds(float minX, float minY, float maxX, float maxY)
    {
        MlScalar min[2], max[2];
        m_role->getBounds(min, max);
        EXPECT_FLOAT_EQ(mlScalarToFloat(min[0]), minX);
        EXPECT_FLOAT_EQ(mlScalarToFloat(min[1]), minY);
        EXPECT_FLOAT_EQ(mlScalarToFloat(max[0]), maxX);
        EXPECT_FLOAT_EQ(mlScalarToFloat(max[1]), maxY);
    }
};

TEST_F(ImageRoleTest, ARoleNotInASetIsDeleted)
{
    // TearDown deletes it.
    EXPECT_EQ(m_role->getActor(), m_actor);
}

TEST_F(ImageRoleTest, AnImageIsLoadedFromItsMediaReference)
{
    load(media("image4x3.png"));
    ASSERT_NE(m_role->getImageData(), nullptr);
    // The bounds are those of the image, at the screen location (0, 0).
    expectBounds(0, 0, 3, 2);
}

TEST_F(ImageRoleTest, AnImageThatIsNotReadLeavesTheRoleAsItWas)
{
    load(media("missing.png"));
    EXPECT_EQ(m_role->getImageData(), nullptr);
    // The bounds of a 2D role with no image.
    expectBounds(0, 0, 639, 479);

    load(media("image4x3.png"));
    const unsigned char *data = m_role->getImageData();
    load(media("missing.png"));
    EXPECT_EQ(m_role->getImageData(), data);
    expectBounds(0, 0, 3, 2);
}

TEST_F(ImageRoleTest, NoMediaReferenceLeavesTheRoleAsItWas)
{
    m_role->load((MleMediaRef *)NULL);
    EXPECT_EQ(m_role->getImageData(), nullptr);
}

TEST_F(ImageRoleTest, AnImageIsLoadedAgainWithNoGrowthOfTheHeap)
{
    load(media("image4x3.png"));
    size_t before = heapBytesInUse();
    for (int i = 0; i < 200; i++)
        load(media("image4x3.png"));
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

#ifdef MLE_DIGITAL_WORKPRINT

MleDwpItem *readWorkprint()
{
    MleDwpInput in;
    if (in.openFile((char *)(std::string(PARTS_TEST_MEDIA) + "/ImageRoleTest.dwp").c_str()) != 0)
        return NULL;
    return MleDwpItem::readAll(&in);
}

#ifdef MLE_REHEARSAL
// The rehearsal player gives the loader a workprint for each request, which
// the loader deletes.
MleDwpItem *giveWorkprint(const char *)
{
    return readWorkprint();
}
#endif

/** The media references are loaded by name from a workprint. */
class ImageRoleWorkprintTest : public ImageRoleTest
{
  protected:
    MleDwpItem *m_root;

    virtual void SetUp()
    {
        ImageRoleTest::SetUp();
        setenv("PARTS_TEST_MEDIA", PARTS_TEST_MEDIA, 1);
        MleImageMediaRef::initClass();
        m_root = NULL;
#ifdef MLE_REHEARSAL
        mlInitPlayer();
        mlAddGetWorkprintMediaRef(giveWorkprint);
#else
        m_root = readWorkprint();
        ASSERT_NE(m_root, nullptr);
        mlSetWorkprint(m_root);
#endif
    }

    virtual void TearDown()
    {
#ifdef MLE_REHEARSAL
        mlClosePlayer();
#else
        mlSetWorkprint(NULL);
        delete m_root;
#endif
        ImageRoleTest::TearDown();
    }
};

TEST_F(ImageRoleWorkprintTest, AnImageIsLoadedByTheNameOfItsMediaReference)
{
    m_role->load("testImage");
    ASSERT_NE(m_role->getImageData(), nullptr);
    expectBounds(0, 0, 3, 2);
}

TEST_F(ImageRoleWorkprintTest, AMediaReferenceWhoseImageIsNotReadLeavesTheRoleAsItWas)
{
    m_role->load("missingImage");
    EXPECT_EQ(m_role->getImageData(), nullptr);
}

TEST_F(ImageRoleWorkprintTest, AMediaReferenceThatIsNotThereLeavesTheRoleAsItWas)
{
    m_role->load("noSuchImage");
    EXPECT_EQ(m_role->getImageData(), nullptr);
}

TEST_F(ImageRoleWorkprintTest, AnImageIsLoadedByNameAgainWithNoGrowthOfTheHeap)
{
    m_role->load("testImage");
    size_t before = heapBytesInUse();
    for (int i = 0; i < 100; i++)
        m_role->load("testImage");
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

#endif /* MLE_DIGITAL_WORKPRINT */

}  // namespace
