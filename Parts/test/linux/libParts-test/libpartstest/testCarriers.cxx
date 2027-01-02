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

// The carriers (only headers): the transform, model, color map and texture
// map of a 3D role, and the camera of a 3D set. A media reference is loaded
// by name from the test workprint, so the model, color map and texture map
// are tested with media in the workprint flavors; in the runtime flavor (where
// they come from a playprint) only with no media.

// Include system header files.
#include <math.h>
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Inventor header files.
#include <Inventor/SbLinear.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSwitch.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoOrthographicCamera.h>

// Include Magic Lantern header files.
#include "math/transfrm.h"
#include "math/rotation.h"
#include "mle/MleActor.h"
#include "mle/MleSet.h"
#include "mle/MleMediaRef.h"
#include "mle/3dnodetp.h"
#include "mle/MleIv3dRole.h"
#include "math/scalar.h"  // iv3dset.h uses MlScalar and does not include it
#include "mle/iv3dset.h"
#include "mle/2dimgd.h"
#include "mle/3dtransc.h"
#include "mle/3dmodelc.h"
#include "mle/3dnodetc.h"
#include "mle/3dcomapc.h"
#include "mle/3dtexmpc.h"
#include "mle/3dcamc.h"

#include "fixtures.h"

namespace {

const float kTolerance = 1e-4f;

class CarrierTest : public ::testing::Test
{
  protected:
    MleActor *m_actor;
    Mle3dRole *m_role;

    virtual void SetUp()
    {
        MleSet::g_currentSet = NULL;
        m_actor = new MleActor;
        m_role = new Mle3dRole(m_actor);
    }

    virtual void TearDown()
    {
        delete m_role;
        delete m_actor;
    }

    SoTransform *transformNode() const
    {
        return (SoTransform *)m_role->getRoot()->getChild(0);
    }
};

/** The angle between two rotations, in radians (q and -q are the same). */
float angleBetween(const SbRotation &a, const SbRotation &b)
{
    SbRotation d = a.inverse() * b;
    SbVec3f axis;
    float angle;
    d.getValue(axis, angle);
    if (angle > M_PI)
        angle = 2 * M_PI - angle;
    return angle;
}

SbRotation toSb(const MlRotation &r)
{
    MlScalar q0, q1, q2, q3;
    r.getValue(q0, q1, q2, q3);
    return SbRotation(mlScalarToFloat(q0), mlScalarToFloat(q1),
                      mlScalarToFloat(q2), mlScalarToFloat(q3));
}

MlVector3 vec(float x, float y, float z)
{
    return MlVector3(ML_SCALAR(x), ML_SCALAR(y), ML_SCALAR(z));
}

void expectSameTransform(const MlTransform &a, const MlTransform &b)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++)
            EXPECT_NEAR(mlScalarToFloat(a[i][j]), mlScalarToFloat(b[i][j]), kTolerance)
                << "element [" << i << "][" << j << "]";
}

// Mle3dTransformCarrier.

TEST_F(CarrierTest, ATransformIsSetOnTheTransformOfTheRole)
{
    MlTransform transform;
    MlRotation rotation(vec(0, 0, 1), ML_SCALAR(M_PI / 2));
    transform.setTransform(vec(1, 2, 3), rotation, vec(1, 1, 1));
    EXPECT_TRUE(Mle3dTransformCarrier::set(m_role, transform));

    SoTransform *node = transformNode();
    EXPECT_TRUE(node->translation.getValue().equals(SbVec3f(1, 2, 3), kTolerance));
    EXPECT_LT(angleBetween(node->rotation.getValue(),
                           SbRotation(SbVec3f(0, 0, 1), M_PI / 2)), kTolerance);
    EXPECT_TRUE(node->scaleFactor.getValue().equals(SbVec3f(1, 1, 1), kTolerance));
}

TEST_F(CarrierTest, ATransformIsGotAsItWasSet)
{
    MlTransform transform;
    transform.setTransform(vec(-1.5f, 0.25f, 4),
                           MlRotation(vec(1, 2, 3), ML_SCALAR(0.7f)),
                           vec(2, 0.5f, 3),
                           MlRotation(vec(0, 1, 0), ML_SCALAR(0.3f)),
                           vec(0.5f, -2, 1));
    ASSERT_TRUE(Mle3dTransformCarrier::set(m_role, transform));
    MlTransform got;
    ASSERT_TRUE(Mle3dTransformCarrier::get(m_role, got));
    expectSameTransform(got, transform);
}

TEST_F(CarrierTest, ANewRoleHasTheIdentityTransform)
{
    MlTransform got;
    ASSERT_TRUE(Mle3dTransformCarrier::get(m_role, got));
    expectSameTransform(got, MlTransform::identity());
}

TEST_F(CarrierTest, ATransformIsNotSetOnARoleWhoseFirstChildIsNotATransform)
{
    m_role->getRoot()->removeChild(0);
    MlTransform got;
    EXPECT_FALSE(Mle3dTransformCarrier::set(m_role, MlTransform::identity()));
    EXPECT_FALSE(Mle3dTransformCarrier::get(m_role, got));
}

TEST_F(CarrierTest, ATransformIsNotSetOnNoRole)
{
    MlTransform got;
    EXPECT_FALSE(Mle3dTransformCarrier::set(NULL, MlTransform::identity()));
    EXPECT_FALSE(Mle3dTransformCarrier::get(NULL, got));
}

#ifdef MLE_DIGITAL_WORKPRINT
// In a workprint flavor a role knows its class, and a carrier of a 3D role
// does nothing to a role of another class. (In the runtime flavor it cannot
// tell, and the role must be a 3D role.)
TEST_F(CarrierTest, TheCarriersDoNothingToARoleThatIsNotA3dRole)
{
    MleActor *actor = new MleActor;
    Mle2dImgRole *role = new Mle2dImgRole(actor);
    MlTransform got;
    EXPECT_FALSE(Mle3dTransformCarrier::set(role, MlTransform::identity()));
    EXPECT_FALSE(Mle3dTransformCarrier::get(role, got));
    EXPECT_FALSE(Mle3dModelCarrier::set(role, MLE_NO_MEDIA));
    int nodeType = -1;
    EXPECT_FALSE(Mle3dNodeTypeCarrier::set(role, Mle3dNodeTypeProperty::CAMERA));
    EXPECT_FALSE(Mle3dNodeTypeCarrier::get(role, nodeType));
    delete role;
    delete actor;
}
#endif /* MLE_DIGITAL_WORKPRINT */

// Mle3dNodeTypeCarrier.

TEST_F(CarrierTest, ANodeTypeIsGotAsItWasSet)
{
    for (int type = Mle3dNodeTypeProperty::TRANSFORM;
         type <= Mle3dNodeTypeProperty::CLIPPING_PLANE; type++)
    {
        int got = -1;
        EXPECT_TRUE(Mle3dNodeTypeCarrier::set(m_role, type));
        EXPECT_TRUE(Mle3dNodeTypeCarrier::get(m_role, got));
        EXPECT_EQ(got, type);
    }
}

TEST_F(CarrierTest, ANodeTypeIsNotSetOnNoRole)
{
    int got = -1;
    EXPECT_FALSE(Mle3dNodeTypeCarrier::set(NULL, Mle3dNodeTypeProperty::CAMERA));
    EXPECT_FALSE(Mle3dNodeTypeCarrier::get(NULL, got));
    EXPECT_EQ(got, -1);
}

// Mle3dModelCarrier.

TEST_F(CarrierTest, NoModelIsSetWithNoMedia)
{
    EXPECT_FALSE(Mle3dModelCarrier::set(m_role, MLE_NO_MEDIA));
    EXPECT_EQ(m_role->getRoot()->getNumChildren(), 1);
}

TEST_F(CarrierTest, NoModelIsSetOnNoRole)
{
    EXPECT_FALSE(Mle3dModelCarrier::set(NULL, MLE_NO_MEDIA));
}

// Mle3dCameraCarrier, on the camera of a 3D set.

class CameraCarrierTest : public ::testing::Test
{
  protected:
    Mle3dSet *m_set;

    virtual void SetUp() { m_set = new Mle3dSet; }
    virtual void TearDown() { delete m_set; }

    SoCamera *camera() const { return m_set->getCamera(); }
};

TEST_F(CameraCarrierTest, ThePositionIsSetAndGot)
{
    MlVector3 position(vec(1, -2, 7));
    EXPECT_EQ(Mle3dCameraCarrier::setPosition(m_set, &position), 0);
    EXPECT_TRUE(camera()->position.getValue().equals(SbVec3f(1, -2, 7), kTolerance));
    EXPECT_TRUE(Mle3dCameraCarrier::getPosition(m_set).equals(vec(1, -2, 7), ML_SCALAR(kTolerance)));
}

TEST_F(CameraCarrierTest, TheOrientationIsSetAndGot)
{
    MlRotation orientation(vec(0, 1, 0), ML_SCALAR(M_PI / 3));
    EXPECT_EQ(Mle3dCameraCarrier::setOrientation(m_set, &orientation), 0);
    // The orientation of the Inventor camera is the same rotation.
    EXPECT_LT(angleBetween(camera()->orientation.getValue(),
                           SbRotation(SbVec3f(0, 1, 0), M_PI / 3)), kTolerance);
    EXPECT_LT(angleBetween(toSb(Mle3dCameraCarrier::getOrientation(m_set)),
                           toSb(orientation)), kTolerance);
}

TEST_F(CameraCarrierTest, TheClippingPlanesAreSetAndGot)
{
    EXPECT_EQ(Mle3dCameraCarrier::setNearClipping(m_set, ML_SCALAR(0.5f)), 0);
    EXPECT_EQ(Mle3dCameraCarrier::setFarClipping(m_set, ML_SCALAR(250)), 0);
    EXPECT_FLOAT_EQ(camera()->nearDistance.getValue(), 0.5f);
    EXPECT_FLOAT_EQ(camera()->farDistance.getValue(), 250);
    EXPECT_FLOAT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getNearClipping(m_set)), 0.5f);
    EXPECT_FLOAT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getFarClipping(m_set)), 250);
}

#ifndef MLE_REHEARSAL
// In rehearsal the set tells the stage of a new aspect ratio (Phase 6).
TEST_F(CameraCarrierTest, TheAspectRatioIsSetAndGot)
{
    EXPECT_EQ(Mle3dCameraCarrier::setAspectRatio(m_set, ML_SCALAR(1.5f)), 0);
    EXPECT_FLOAT_EQ(camera()->aspectRatio.getValue(), 1.5f);
    EXPECT_FLOAT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getAspectRatio(m_set)), 1.5f);
}
#endif

TEST_F(CameraCarrierTest, TheCameraIsPerspectiveWithAFieldOfView)
{
    EXPECT_TRUE(camera()->isOfType(SoPerspectiveCamera::getClassTypeId()));
    EXPECT_EQ(Mle3dCameraCarrier::setPerspectiveFieldOfView(m_set, ML_SCALAR(0.6f)), 0);
    EXPECT_FLOAT_EQ(((SoPerspectiveCamera *)camera())->heightAngle.getValue(), 0.6f);
    EXPECT_FLOAT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getPerspectiveFieldOfView(m_set)), 0.6f);
    EXPECT_FLOAT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getOrthographicViewHeight(m_set)), 0);
}

TEST_F(CameraCarrierTest, AViewHeightMakesTheCameraOrthographicWithTheSameState)
{
    MlRotation orientation(vec(1, 0, 0), ML_SCALAR(0.4f));
    MlVector3 position(vec(3, 4, 5));
    Mle3dCameraCarrier::setPosition(m_set, &position);
    Mle3dCameraCarrier::setOrientation(m_set, &orientation);
    Mle3dCameraCarrier::setNearClipping(m_set, ML_SCALAR(2));
    Mle3dCameraCarrier::setFarClipping(m_set, ML_SCALAR(90));

    EXPECT_EQ(Mle3dCameraCarrier::setOrthographicViewHeight(m_set, ML_SCALAR(8)), 0);
    ASSERT_TRUE(camera()->isOfType(SoOrthographicCamera::getClassTypeId()));
    EXPECT_FLOAT_EQ(((SoOrthographicCamera *)camera())->height.getValue(), 8);
    EXPECT_FLOAT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getOrthographicViewHeight(m_set)), 8);
    EXPECT_FLOAT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getPerspectiveFieldOfView(m_set)), 0);
    EXPECT_TRUE(camera()->position.getValue().equals(SbVec3f(3, 4, 5), kTolerance));
    EXPECT_LT(angleBetween(camera()->orientation.getValue(), toSb(orientation)), kTolerance);
    EXPECT_FLOAT_EQ(camera()->nearDistance.getValue(), 2);
    EXPECT_FLOAT_EQ(camera()->farDistance.getValue(), 90);

    // And back to perspective, with the same state.
    Mle3dCameraCarrier::setPerspectiveFieldOfView(m_set, ML_SCALAR(0.5f));
    ASSERT_TRUE(camera()->isOfType(SoPerspectiveCamera::getClassTypeId()));
    EXPECT_TRUE(camera()->position.getValue().equals(SbVec3f(3, 4, 5), kTolerance));
    EXPECT_FLOAT_EQ(camera()->farDistance.getValue(), 90);
}

TEST_F(CameraCarrierTest, NothingIsDoneToNoSet)
{
    MlVector3 position(vec(1, 2, 3));
    MlRotation orientation(vec(0, 0, 1), ML_SCALAR(1));
    EXPECT_NE(Mle3dCameraCarrier::setPosition(NULL, &position), 0);
    EXPECT_NE(Mle3dCameraCarrier::setOrientation(NULL, &orientation), 0);
    EXPECT_NE(Mle3dCameraCarrier::setNearClipping(NULL, ML_SCALAR(1)), 0);
    EXPECT_NE(Mle3dCameraCarrier::setFarClipping(NULL, ML_SCALAR(1)), 0);
    EXPECT_NE(Mle3dCameraCarrier::setAspectRatio(NULL, ML_SCALAR(1)), 0);
    EXPECT_NE(Mle3dCameraCarrier::setPerspectiveFieldOfView(NULL, ML_SCALAR(1)), 0);
    EXPECT_NE(Mle3dCameraCarrier::setOrthographicViewHeight(NULL, ML_SCALAR(1)), 0);
    EXPECT_TRUE(Mle3dCameraCarrier::getPosition(NULL).equals(vec(0, 0, 0), ML_SCALAR(0)));
    EXPECT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getNearClipping(NULL)), 0);
    EXPECT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getFarClipping(NULL)), 0);
    EXPECT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getAspectRatio(NULL)), 0);
    EXPECT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getPerspectiveFieldOfView(NULL)), 0);
    EXPECT_EQ(mlScalarToFloat(Mle3dCameraCarrier::getOrthographicViewHeight(NULL)), 0);
    Mle3dCameraCarrier::getOrientation(NULL);
}

#ifdef MLE_DIGITAL_WORKPRINT

// The carriers that load media, with the media references of the test
// workprint.
class MediaCarrierTest : public CarrierTest
{
  protected:
    virtual void SetUp()
    {
        CarrierTest::SetUp();
        openTestWorkprint();
    }

    virtual void TearDown()
    {
        closeTestWorkprint();
        CarrierTest::TearDown();
    }
};

TEST_F(MediaCarrierTest, AModelIsAddedAfterTheTransform)
{
    EXPECT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    SoSeparator *root = m_role->getRoot();
    ASSERT_EQ(root->getNumChildren(), 2);
    EXPECT_TRUE(root->getChild(0)->isOfType(SoTransform::getClassTypeId()));
    ASSERT_TRUE(root->getChild(1)->isOfType(SoSeparator::getClassTypeId()));
    // The model is held by the root only.
    EXPECT_EQ(root->getChild(1)->getRefCount(), 1);
}

TEST_F(MediaCarrierTest, AModelReplacesTheModelBefore)
{
    ASSERT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    SoNode *first = m_role->getRoot()->getChild(1);
    EXPECT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    ASSERT_EQ(m_role->getRoot()->getNumChildren(), 2);
    EXPECT_NE(m_role->getRoot()->getChild(1), first);
}

TEST_F(MediaCarrierTest, NoMediaRemovesTheModel)
{
    ASSERT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    EXPECT_FALSE(Mle3dModelCarrier::set(m_role, MLE_NO_MEDIA));
    EXPECT_EQ(m_role->getRoot()->getNumChildren(), 1);
}

// The runtime attaches the child roles before an actor sets its model.
TEST_F(MediaCarrierTest, TheModelIsSetWithoutTheChildRoles)
{
    MleActor childActor;
    Mle3dRole *child = new Mle3dRole(&childActor);
    m_role->addChild(child);
    SoSeparator *root = m_role->getRoot();

    EXPECT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    ASSERT_EQ(root->getNumChildren(), 3);
    EXPECT_EQ(root->getChild(2), child->getRoot());
    SoNode *first = root->getChild(1);

    EXPECT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    ASSERT_EQ(root->getNumChildren(), 3);
    EXPECT_NE(root->getChild(1), first);
    EXPECT_EQ(root->getChild(2), child->getRoot());

    EXPECT_FALSE(Mle3dModelCarrier::set(m_role, MLE_NO_MEDIA));
    ASSERT_EQ(root->getNumChildren(), 2);
    EXPECT_EQ(root->getChild(1), child->getRoot());

    delete child;
    EXPECT_EQ(root->getNumChildren(), 1);
}

TEST_F(MediaCarrierTest, TheModelAndTheNodeOfTheTypeAreKeptApart)
{
    SoSeparator *root = m_role->getRoot();
    EXPECT_TRUE(Mle3dNodeTypeCarrier::set(m_role, Mle3dNodeTypeProperty::CAMERA));
    EXPECT_TRUE(Mle3dModelCarrier::set(m_role, "testModel"));
    ASSERT_EQ(root->getNumChildren(), 3);
    EXPECT_TRUE(root->getChild(1)->isOfType(SoPerspectiveCamera::getClassTypeId()));
    SoNode *model = root->getChild(2);

    EXPECT_TRUE(Mle3dNodeTypeCarrier::set(m_role, Mle3dNodeTypeProperty::GEOMETRY));
    ASSERT_EQ(root->getNumChildren(), 2);
    EXPECT_EQ(root->getChild(1), model);

    EXPECT_FALSE(Mle3dModelCarrier::set(m_role, MLE_NO_MEDIA));
    EXPECT_EQ(root->getNumChildren(), 1);
}

TEST_F(MediaCarrierTest, AModelThatIsNotReadIsNotSet)
{
    EXPECT_FALSE(Mle3dModelCarrier::set(m_role, "missingModel"));
    EXPECT_EQ(m_role->getRoot()->getNumChildren(), 1);
}

TEST_F(MediaCarrierTest, AMediaReferenceThatIsNotThereSetsNoModel)
{
    EXPECT_FALSE(Mle3dModelCarrier::set(m_role, "noSuchModel"));
    EXPECT_EQ(m_role->getRoot()->getNumChildren(), 1);
}

TEST_F(MediaCarrierTest, AModelIsSetAgainWithNoGrowthOfTheHeap)
{
    Mle3dModelCarrier::set(m_role, "testModel");
    size_t before = heapBytesInUse();
    for (int i = 0; i < 100; i++)
        Mle3dModelCarrier::set(m_role, "testModel");
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

// The color map and texture map media references are not implemented
// (Phase 2): the carriers set nothing, and do not fail.

TEST_F(MediaCarrierTest, NoColorMapIsSet)
{
    EXPECT_FALSE(Mle3dColorMapCarrier::set(m_role, "testColorMap"));
    EXPECT_FALSE(Mle3dColorMapCarrier::set(m_role, "noSuchColorMap"));
    EXPECT_FALSE(Mle3dColorMapCarrier::set(m_role, MLE_NO_MEDIA));
    Mle3dColorMapCarrier::set(m_role, "testColorMap");
    size_t before = heapBytesInUse();
    for (int i = 0; i < 100; i++)
        Mle3dColorMapCarrier::set(m_role, "testColorMap");
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

TEST_F(MediaCarrierTest, NoTextureMapIsSet)
{
    EXPECT_FALSE(Mle3dTextureMapCarrier::set(m_role, "testTextureMap"));
    EXPECT_FALSE(Mle3dTextureMapCarrier::set(m_role, "noSuchTextureMap"));
    EXPECT_FALSE(Mle3dTextureMapCarrier::set(m_role, MLE_NO_MEDIA));
    Mle3dTextureMapCarrier::set(m_role, "testTextureMap");
    size_t before = heapBytesInUse();
    for (int i = 0; i < 100; i++)
        Mle3dTextureMapCarrier::set(m_role, "testTextureMap");
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

#endif /* MLE_DIGITAL_WORKPRINT */

}  // namespace
