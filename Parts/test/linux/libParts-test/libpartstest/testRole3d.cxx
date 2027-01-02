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

// Mle3dRole: the scene graph of a 3D role (a separator whose first child is
// a transform, then the node of its type), its parent, the reference to its
// root, and in rehearsal the pick registry.

// Include system header files.
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Inventor header files.
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoDirectionalLight.h>

// Include Magic Lantern header files.
#include "mle/MleActor.h"
#include "mle/MleSet.h"
#include "mle/3dnodetp.h"
#include "mle/MleIv3dRole.h"
#include "math/scalar.h"  // iv3dset.h uses MlScalar and does not include it
#include "mle/iv3dset.h"

#include "fixtures.h"

namespace {

class Role3dTest : public ::testing::Test
{
  protected:
    virtual void SetUp()
    {
        // A role takes the current set; these are in none unless attached.
        MleSet::g_currentSet = NULL;
    }

    /** A 3D role of the node type, with an actor of its own. */
    static Mle3dRole *newRole(int nodeType = Mle3dNodeTypeProperty::GEOMETRY)
    {
        return new Mle3dRole(new MleActor, nodeType);
    }

    /** Deletes the role, and then its actor. */
    static void deleteRole(Mle3dRole *role)
    {
        MleActor *actor = role->getActor();
        delete role;
        delete actor;
    }
};

struct NodeType
{
    const char *name;
    int type;
    int children;            // of the root, with the transform
    SoType (*second)(void);  // the type of the second child, if there is one
};

SoType perspectiveCamera() { return SoPerspectiveCamera::getClassTypeId(); }
SoType directionalLight() { return SoDirectionalLight::getClassTypeId(); }

const NodeType kNodeTypes[] =
{
    { "Transform", Mle3dNodeTypeProperty::TRANSFORM, 1, NULL },
    { "Camera", Mle3dNodeTypeProperty::CAMERA, 2, perspectiveCamera },
    { "Light", Mle3dNodeTypeProperty::LIGHT, 2, directionalLight },
    { "Geometry", Mle3dNodeTypeProperty::GEOMETRY, 1, NULL },
    { "BoundingBox", Mle3dNodeTypeProperty::BOUNDING_BOX, 1, NULL },
    { "ClippingPlane", Mle3dNodeTypeProperty::CLIPPING_PLANE, 1, NULL },
    { "Unknown", 99, 1, NULL },
};

class Role3dNodeTypeTest : public Role3dTest,
                           public ::testing::WithParamInterface<NodeType> {};

TEST_P(Role3dNodeTypeTest, TheRootIsASeparatorWithATransformFirst)
{
    const NodeType &nodeType = GetParam();
    Mle3dRole *role = newRole(nodeType.type);
    SoSeparator *root = role->getRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_EQ(root->getNumChildren(), nodeType.children);
    ASSERT_TRUE(root->getChild(0)->isOfType(SoTransform::getClassTypeId()));
    EXPECT_TRUE(((SoTransform *)root->getChild(0))->translation.getValue() == SbVec3f(0, 0, 0));
    EXPECT_TRUE(((SoTransform *)root->getChild(0))->scaleFactor.getValue() == SbVec3f(1, 1, 1));
    EXPECT_TRUE(((SoTransform *)root->getChild(0))->rotation.getValue() == SbRotation::identity());
    if (nodeType.second != NULL)
        EXPECT_TRUE(root->getChild(1)->isOfType(nodeType.second()));
    deleteRole(role);
}

INSTANTIATE_TEST_SUITE_P(Role3d, Role3dNodeTypeTest, ::testing::ValuesIn(kNodeTypes),
    [](const ::testing::TestParamInfo<NodeType> &info) { return std::string(info.param.name); });

TEST_F(Role3dTest, TheRoleHoldsAReferenceToItsRoot)
{
    Mle3dRole *role = newRole();
    EXPECT_EQ(role->getRoot()->getRefCount(), 1);
    deleteRole(role);
}

TEST_F(Role3dTest, ARoleThatIsNotAttachedIsDeletedWithItsGraph)
{
    deleteRole(newRole());
    size_t before = heapBytesInUse();
    for (int i = 0; i < 300; i++)
        deleteRole(newRole(Mle3dNodeTypeProperty::CAMERA));
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

TEST_F(Role3dTest, AChildIsAddedUnderItsParent)
{
    Mle3dRole *parent = newRole();
    Mle3dRole *child = newRole();
    parent->addChild(child);
    EXPECT_EQ(parent->getRoot()->getNumChildren(), 2);
    EXPECT_EQ(parent->getRoot()->findChild(child->getRoot()), 1);
    EXPECT_EQ(child->getRoot()->getRefCount(), 2);
    deleteRole(child);
    deleteRole(parent);
}

TEST_F(Role3dTest, ADeletedChildIsRemovedFromItsParent)
{
    Mle3dRole *parent = newRole();
    Mle3dRole *child = newRole();
    parent->addChild(child);
    SoSeparator *childRoot = child->getRoot();
    childRoot->ref();
    deleteRole(child);
    EXPECT_EQ(parent->getRoot()->findChild(childRoot), -1);
    EXPECT_EQ(childRoot->getRefCount(), 1);
    childRoot->unref();
    deleteRole(parent);
}

TEST_F(Role3dTest, ARoleIsAttachedToASetAndRemovedFromItWhenDeleted)
{
    Mle3dSet *set = new Mle3dSet;
    Mle3dRole *role = newRole();
    set->attach(NULL, role);
    SoSeparator *root = role->getRoot();
    root->ref();
    EXPECT_GE(set->getRoot()->findChild(root), 0);
    deleteRole(role);
    EXPECT_EQ(set->getRoot()->findChild(root), -1);
    EXPECT_EQ(root->getRefCount(), 1);
    root->unref();
    delete set;
}

TEST_F(Role3dTest, ARoleIsAttachedToAnotherInASet)
{
    Mle3dSet *set = new Mle3dSet;
    Mle3dRole *parent = newRole();
    Mle3dRole *child = newRole();
    set->attach(NULL, parent);
    set->attach(parent, child);
    EXPECT_EQ(set->getRoot()->findChild(child->getRoot()), -1);
    EXPECT_EQ(parent->getRoot()->findChild(child->getRoot()), 1);
    deleteRole(child);
    EXPECT_EQ(parent->getRoot()->getNumChildren(), 1);
    deleteRole(parent);
    delete set;
}

TEST_F(Role3dTest, ARoleIsDeletedAfterItsSet)
{
    Mle3dSet *set = new Mle3dSet;
    Mle3dRole *role = newRole();
    set->attach(NULL, role);
    delete set;
    deleteRole(role);
}

// The actor of a parent sets the type of its role after the children are
// attached, so the role keeps its root, and all that is under it.
TEST_F(Role3dTest, ANewNodeTypeKeepsTheRootAndItsPlace)
{
    Mle3dRole *parent = newRole();
    Mle3dRole *role = newRole(Mle3dNodeTypeProperty::GEOMETRY);
    parent->addChild(role);
    SoSeparator *root = role->getRoot();

    role->setNodeType(Mle3dNodeTypeProperty::CAMERA);
    EXPECT_EQ(role->getRoot(), root);
    ASSERT_EQ(root->getNumChildren(), 2);
    EXPECT_TRUE(root->getChild(1)->isOfType(SoPerspectiveCamera::getClassTypeId()));
    EXPECT_EQ(root->getRefCount(), 2);
    EXPECT_EQ(parent->getRoot()->findChild(root), 1);

    deleteRole(role);
    EXPECT_EQ(parent->getRoot()->getNumChildren(), 1);
    deleteRole(parent);
}

TEST_F(Role3dTest, ANewNodeTypeReplacesOnlyTheNodeOfTheOldType)
{
    Mle3dRole *parent = newRole();
    Mle3dRole *child = newRole();
    parent->addChild(child);
    SoSeparator *root = parent->getRoot();
    SoTransform *transform = (SoTransform *)root->getChild(0);
    transform->translation.setValue(1, 2, 3);

    parent->setNodeType(Mle3dNodeTypeProperty::CAMERA);
    ASSERT_EQ(root->getNumChildren(), 3);
    EXPECT_TRUE(root->getChild(1)->isOfType(SoPerspectiveCamera::getClassTypeId()));
    EXPECT_EQ(root->getChild(2), child->getRoot());

    parent->setNodeType(Mle3dNodeTypeProperty::LIGHT);
    ASSERT_EQ(root->getNumChildren(), 3);
    EXPECT_TRUE(root->getChild(1)->isOfType(SoDirectionalLight::getClassTypeId()));
    EXPECT_EQ(root->getChild(2), child->getRoot());

    parent->setNodeType(Mle3dNodeTypeProperty::TRANSFORM);
    ASSERT_EQ(root->getNumChildren(), 2);
    EXPECT_EQ(root->getChild(0), transform);
    EXPECT_TRUE(transform->translation.getValue() == SbVec3f(1, 2, 3));
    EXPECT_EQ(root->getChild(1), child->getRoot());

    deleteRole(child);
    EXPECT_EQ(root->getNumChildren(), 1);
    deleteRole(parent);
}

TEST_F(Role3dTest, TheSameNodeTypeChangesNothing)
{
    Mle3dRole *role = newRole(Mle3dNodeTypeProperty::LIGHT);
    SoNode *light = role->getRoot()->getChild(1);
    role->setNodeType(Mle3dNodeTypeProperty::LIGHT);
    ASSERT_EQ(role->getRoot()->getNumChildren(), 2);
    EXPECT_EQ(role->getRoot()->getChild(1), light);
    deleteRole(role);
}

TEST_F(Role3dTest, ANewNodeTypeLeavesNoGrowthOfTheHeap)
{
    Mle3dRole *role = newRole();
    role->setNodeType(Mle3dNodeTypeProperty::CAMERA);
    size_t before = heapBytesInUse();
    for (int i = 0; i < 300; i++)
        role->setNodeType(i % 2 ? Mle3dNodeTypeProperty::CAMERA : Mle3dNodeTypeProperty::LIGHT);
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
    deleteRole(role);
}

#ifdef MLE_REHEARSAL
// The pick registry finds the role of a picked root.
TEST_F(Role3dTest, ARoleIsInThePickRegistryUntilItIsDeleted)
{
    Mle3dRole *role = newRole();
    SoSeparator *root = role->getRoot();
    root->ref();
    EXPECT_EQ(Mle3dRole::g_pickRegistry.find(root), (void *)role);

    role->setNodeType(Mle3dNodeTypeProperty::LIGHT);
    EXPECT_EQ(Mle3dRole::g_pickRegistry.find(root), (void *)role);

    deleteRole(role);
    EXPECT_EQ(Mle3dRole::g_pickRegistry.find(root), nullptr);
    root->unref();
}
#endif /* MLE_REHEARSAL */

}  // namespace
