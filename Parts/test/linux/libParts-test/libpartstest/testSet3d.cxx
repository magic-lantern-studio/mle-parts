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

// Mle3dSet: its graph (the root, the switch over a perspective and an
// orthographic camera, and in a workprint flavor a headlight that follows
// the camera), its camera, and its deletion; with a stage, the aspect ratio
// of the stage and, in rehearsal, the screen coordinates and picking.

// Include system header files.
#include <math.h>
#include <string.h>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Inventor header files.
#include <Inventor/SbLinear.h>
#include <Inventor/SoPath.h>
#include <Inventor/nodes/SoCube.h>
#include <Inventor/nodes/SoRotation.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSwitch.h>
#include <Inventor/nodes/SoTransformSeparator.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoOrthographicCamera.h>

// Include Magic Lantern header files.
#include "math/scalar.h"  // iv3dset.h uses MlScalar and does not include it
#include "math/transfrm.h"
#include "math/rotation.h"
#include "mle/MleActor.h"
#include "mle/MleSet.h"
#include "mle/MleIv3dRole.h"
#include "mle/iv3dset.h"
#include "mle/ivstage.h"
#include "mle/3dmodelc.h"
#include "mle/MleStageFuncs.h"

#include "fixtures.h"

namespace {

const float kTolerance = 1e-4f;

MlVector3 vec(float x, float y, float z)
{
    return MlVector3(ML_SCALAR(x), ML_SCALAR(y), ML_SCALAR(z));
}

float angleBetween(const SbRotation &a, const SbRotation &b)
{
    SbVec3f axis;
    float angle;
    (a.inverse() * b).getValue(axis, angle);
    return angle > M_PI ? 2 * M_PI - angle : angle;
}

SbRotation toSb(const MlRotation &r)
{
    MlScalar q0, q1, q2, q3;
    r.getValue(q0, q1, q2, q3);
    return SbRotation(mlScalarToFloat(q0), mlScalarToFloat(q1),
                      mlScalarToFloat(q2), mlScalarToFloat(q3));
}

class Set3dTest : public ::testing::Test
{
  protected:
    Mle3dSet *m_set;
#if defined(MLE_REHEARSAL)
    // In rehearsal the set tells the stage when its camera changes; a stage
    // that is not initialized has no active set, and does nothing.
    MleIvStage *m_stage;
#endif

    virtual void SetUp()
    {
        MleSet::g_currentSet = NULL;
#if defined(MLE_REHEARSAL)
        m_stage = new MleIvStage;
#endif
        m_set = new Mle3dSet;
    }

    virtual void TearDown()
    {
        delete m_set;
#if defined(MLE_REHEARSAL)
        delete m_stage;
#endif
    }
};

TEST_F(Set3dTest, TheSetHoldsItsRootWithASwitchOverTwoCameras)
{
    SoSeparator *root = m_set->getRoot();
    EXPECT_EQ(root->getRefCount(), 1);
    SoSwitch *cameras = m_set->getCameraSwitch();
    ASSERT_EQ(root->findChild(cameras), 0);
    ASSERT_EQ(cameras->getNumChildren(), 2);
    EXPECT_TRUE(cameras->getChild(0)->isOfType(SoPerspectiveCamera::getClassTypeId()));
    EXPECT_TRUE(cameras->getChild(1)->isOfType(SoOrthographicCamera::getClassTypeId()));
    EXPECT_EQ(cameras->whichChild.getValue(), 0);
    EXPECT_EQ(m_set->getCamera(), cameras->getChild(0));
    for (int i = 0; i < 2; i++)
        EXPECT_TRUE(((SoCamera *)cameras->getChild(i))->position.getValue()
                    .equals(SbVec3f(0, 0, 3), kTolerance));
}

#if defined(MLE_DIGITAL_WORKPRINT)
TEST_F(Set3dTest, AHeadlightFollowsTheCamera)
{
    SoNode *headlight = m_set->getRoot()->getChild(1);
    ASSERT_TRUE(headlight->isOfType(SoTransformSeparator::getClassTypeId()));
    SoNode *rotation = ((SoTransformSeparator *)headlight)->getChild(0);
    ASSERT_TRUE(rotation->isOfType(SoRotation::getClassTypeId()));

    MlRotation orientation(vec(0, 1, 0), ML_SCALAR(0.8f));
    m_set->setCameraOrientation(&orientation);
    EXPECT_LT(angleBetween(((SoRotation *)rotation)->rotation.getValue(),
                           toSb(orientation)), kTolerance);
}
#endif

TEST_F(Set3dTest, TheCameraIsSetAndGot)
{
    MlVector3 position(vec(1, 2, 10));
    MlRotation orientation(vec(1, 1, 0), ML_SCALAR(0.5f));
    EXPECT_EQ(m_set->setCameraPosition(&position), 0);
    EXPECT_EQ(m_set->setCameraOrientation(&orientation), 0);
    EXPECT_EQ(m_set->setCameraNearClipping(ML_SCALAR(0.25f)), 0);
    EXPECT_EQ(m_set->setCameraFarClipping(ML_SCALAR(500)), 0);
    EXPECT_EQ(m_set->setCameraAspect(ML_SCALAR(2)), 0);

    MlVector3 gotPosition;
    MlRotation gotOrientation;
    m_set->getCameraPosition(&gotPosition);
    m_set->getCameraOrientation(&gotOrientation);
    EXPECT_TRUE(gotPosition.equals(position, ML_SCALAR(kTolerance)));
    EXPECT_LT(angleBetween(toSb(gotOrientation), toSb(orientation)), kTolerance);
    EXPECT_LT(angleBetween(m_set->getCamera()->orientation.getValue(),
                           SbRotation(SbVec3f(1, 1, 0), 0.5f)), kTolerance);
    EXPECT_FLOAT_EQ(mlScalarToFloat(m_set->getCameraNearClipping()), 0.25f);
    EXPECT_FLOAT_EQ(mlScalarToFloat(m_set->getCameraFarClipping()), 500);
    EXPECT_FLOAT_EQ(mlScalarToFloat(m_set->getCameraAspect()), 2);
}

TEST_F(Set3dTest, ACameraTransformIsSetAndGot)
{
    MlTransform transform;
    transform.setTransform(vec(4, -1, 6), MlRotation(vec(0, 0, 1), ML_SCALAR(1.2f)),
                           vec(1, 1, 1));
    EXPECT_EQ(m_set->setCameraTransform(&transform), 0);
    MlTransform got;
    m_set->getCameraTransform(&got);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++)
            EXPECT_NEAR(mlScalarToFloat(got[i][j]), mlScalarToFloat(transform[i][j]),
                        kTolerance) << "[" << i << "][" << j << "]";
}

#if defined(MLE_DIGITAL_PLAYPRINT)
// With no workprint, the size of the stage is taken to be 640 x 480.
TEST_F(Set3dTest, AnAspectOfZeroIsTheAspectOfTheStage)
{
    m_set->setCameraAspect(ML_SCALAR_ZERO);
    EXPECT_NEAR(mlScalarToFloat(m_set->getCameraAspect()), 640.0f / 480.0f, kTolerance);
}
#endif

TEST_F(Set3dTest, ASetIsDeletedWithItsGraph)
{
    delete new Mle3dSet;
    size_t before = heapBytesInUse();
    for (int i = 0; i < 300; i++)
        delete new Mle3dSet;
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

// A role keeps the root of its set until it is deleted.
TEST_F(Set3dTest, ARoleIsDeletedAfterItsSet)
{
    for (int i = 0; i < 2; i++)
    {
        size_t before = heapBytesInUse();
        for (int j = 0; j < 100; j++)
        {
            Mle3dSet *set = new Mle3dSet;
            MleActor *actor = new MleActor;
            Mle3dRole *role = new Mle3dRole(actor);
            set->attach(NULL, role);
            delete set;
            delete role;
            delete actor;
        }
        // The first round may grow the heap of Inventor.
        if (i == 1)
            EXPECT_LT(heapGrowthSince(before), kHeapNoise);
    }
}

#if defined(MLE_DIGITAL_WORKPRINT)
// The headlight sensor goes with the set: a camera that outlives it (here,
// held by the test) does not call the set.
TEST_F(Set3dTest, ADeletedSetNoLongerFollowsItsCamera)
{
    Mle3dSet *set = new Mle3dSet;
    SoCamera *camera = set->getCamera();
    camera->ref();
    delete set;
    camera->orientation.setValue(SbRotation(SbVec3f(0, 1, 0), 1.0f));
    camera->unref();
}
#endif

#if defined(MLE_REHEARSAL)
TEST_F(Set3dTest, TheToolsAreGivenTheFunctionsOfTheSet)
{
    const char **functions = m_set->getFunctions();
    ASSERT_NE(functions, nullptr);
    EXPECT_EQ(functions[0], nullptr);

    char renderModes[] = SET_ATTR_RENDER_MODES;
    const char **modes = m_set->getFunctionAttributes(renderModes);
    ASSERT_NE(modes, nullptr);
    int count = 0;
    while (modes[count] != NULL)
        count++;
    EXPECT_EQ(count, 7);
    EXPECT_STREQ(modes[0], RENDER_AS_IS);

    char unknown[] = "noSuchFunction";
    EXPECT_EQ(m_set->getFunctionAttributes(unknown), nullptr);
}
#endif

// With a stage.

class Set3dDisplayTest : public StageTest
{
  protected:
    Mle3dSet *m_set;

    virtual void SetUp()
    {
        StageTest::SetUp();
        MleSet::g_currentSet = NULL;
        m_set = new Mle3dSet;
        m_set->init();
    }

    virtual void TearDown()
    {
        delete m_set;
        StageTest::TearDown();
    }
};

TEST_F(Set3dDisplayTest, TheStageHasTheRootOfTheSet)
{
    EXPECT_EQ(m_set->getRoot()->getRefCount(), 2);
}

TEST_F(Set3dDisplayTest, ADeletedSetIsTakenOffTheStage)
{
    Mle3dSet *set = new Mle3dSet;
    set->init();
    SoSeparator *root = set->getRoot();
    root->ref();
    EXPECT_EQ(root->getRefCount(), 3);
    delete set;
    EXPECT_EQ(root->getRefCount(), 1);
    root->unref();
    // The other set is still on the stage.
    EXPECT_EQ(m_set->getRoot()->getRefCount(), 2);
}

TEST_F(Set3dDisplayTest, ASetThatWasNotAddedIsDeleted)
{
    delete new Mle3dSet;
    EXPECT_EQ(m_set->getRoot()->getRefCount(), 2);
}

#if defined(MLE_DIGITAL_WORKPRINT)
// The stage and the camera carrier reach a set through its interfaces.
TEST_F(Set3dDisplayTest, TheSetIsOfItsInterfaces)
{
    EXPECT_TRUE(m_set->isa("MleIv3dSetInterface"));
    EXPECT_TRUE(m_set->isa("Mle3dSetInterface"));
    EXPECT_TRUE(m_set->isa("MleSet"));
}
#endif

#if defined(MLE_DIGITAL_WORKPRINT)
TEST_F(Set3dDisplayTest, AnAspectOfZeroIsTheAspectOfTheStage)
{
    m_set->setCameraAspect(ML_SCALAR_ZERO);
    EXPECT_NEAR(mlScalarToFloat(m_set->getCameraAspect()), 640.0f / 480.0f, kTolerance);
}

/** A set with the model of the test workprint at the origin. */
class Set3dModelDisplayTest : public Set3dDisplayTest
{
  protected:
    MleActor *m_actor;
    Mle3dRole *m_role;

    virtual void SetUp()
    {
        Set3dDisplayTest::SetUp();
        openTestWorkprint();
        m_actor = new MleActor;
        m_role = new Mle3dRole(m_actor);
        m_set->attach(NULL, m_role);
        ASSERT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    }

    virtual void TearDown()
    {
        delete m_role;
        delete m_actor;
        closeTestWorkprint();
        Set3dDisplayTest::TearDown();
    }
};
#endif /* MLE_DIGITAL_WORKPRINT */

#if defined(MLE_REHEARSAL)
// The camera is at (0, 0, 3) looking down -z with a field of view of pi/4,
// and the stage is 640 x 480: a point of the screen is projected onto the
// plane 20 in front of the camera (z = -17).
TEST_F(Set3dDisplayTest, AScreenPointIsProjectedInFrontOfTheCamera)
{
    MlScalar coord[3];
    m_set->projectScreenCoordinates(320, 240, coord);
    EXPECT_NEAR(mlScalarToFloat(coord[0]), 0, kTolerance);
    EXPECT_NEAR(mlScalarToFloat(coord[1]), 0, kTolerance);
    EXPECT_NEAR(mlScalarToFloat(coord[2]), -17, kTolerance);

    // The left edge, half way up.
    m_set->projectScreenCoordinates(0, 240, coord);
    float halfWidth = 20 * tanf(M_PI / 8) * 640.0f / 480.0f;
    EXPECT_NEAR(mlScalarToFloat(coord[0]), -halfWidth, 1e-3);
    EXPECT_NEAR(mlScalarToFloat(coord[1]), 0, 1e-3);
}

// The cube of the model is 2 x 1 x 1 at the origin: the middle of the
// screen is on its front face (z = 0.5).
TEST_F(Set3dModelDisplayTest, AScreenPointIsIntersectedWithTheModel)
{
    MlScalar coord[3];
    m_set->intersectScreenCoordinates(320, 240, coord);
    EXPECT_NEAR(mlScalarToFloat(coord[0]), 0, kTolerance);
    EXPECT_NEAR(mlScalarToFloat(coord[1]), 0, kTolerance);
    EXPECT_NEAR(mlScalarToFloat(coord[2]), 0.5f, kTolerance);

    // A corner of the screen misses it.
    m_set->intersectScreenCoordinates(5, 5, coord);
    EXPECT_EQ(mlScalarToFloat(coord[0]), 0);
    EXPECT_EQ(mlScalarToFloat(coord[1]), 0);
    EXPECT_EQ(mlScalarToFloat(coord[2]), 0);
}

TEST_F(Set3dModelDisplayTest, AScreenPointIsIntersectedAgainWithNoGrowthOfTheHeap)
{
    MlScalar coord[3];
    m_set->intersectScreenCoordinates(320, 240, coord);
    size_t before = heapBytesInUse();
    for (int i = 0; i < 300; i++)
        m_set->intersectScreenCoordinates(320, 240, coord);
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

TEST_F(Set3dModelDisplayTest, ThePickPathEndsAtThePickedShape)
{
    SoPath *path = m_set->getPickPath(SbVec2s(320, 240));
    ASSERT_NE(path, nullptr);
    path->ref();
    EXPECT_TRUE(path->getTail()->isOfType(SoCube::getClassTypeId()));
    EXPECT_EQ(path->getHead(), m_set->getRoot());
    path->unref();

    EXPECT_EQ(m_set->getPickPath(SbVec2s(5, 5)), nullptr);
}
#endif /* MLE_REHEARSAL */

}  // namespace
