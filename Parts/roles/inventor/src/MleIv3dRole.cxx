/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file MleIv3dRole.h
 * @ingroup MleParts
 *
 * This file contains the class implementation for a 3D Role targeting
 * the Inventor platfrom.
 */

// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2017-2025 Wizzer Works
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

// Include system header files.
#include <stdio.h>

// Include Inventor header files.
#include <Inventor/nodes/SoGroup.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoTexture2.h>

// Include Magic Lantern math header files.
#include "math/transfrm.h"

// Include Magic Lantern parts header files.
#include "mle/MleLoad.h"
#include "mle/MleActor.h"
#include "mle/MleIv3dRole.h"
#include "mle/Mle3dModelMediaRefInterface.h"
#include "mle/Mle3dColorMapMediaRefInterface.h"
#include "mle/Mle3dTextureMapMediaRefInterface.h"

#include "mle/mlMalloc.h"


MLE_ROLE_SOURCE(Mle3dRole,MleIv3dRoleInterface);

Mle3dRole::Mle3dRole(MleActor *actor, int nodeType)
 : MleIv3dRoleInterface(actor)
{
    m_root = NULL;
    m_ivParent = NULL;
    m_model = NULL;
    setNodeType(nodeType);
}

Mle3dRole::~Mle3dRole()
{
    // Remove the node from the graph.
    if ( m_root )
    {
#if defined(MLE_REHEARSAL)
		g_pickRegistry.remove(m_root);
#endif /* MLE_REHEARSAL */

		// Remove ourselves from our parent, and let go of the root:
		// this should bring refcount to zero and delete it.
		if ( m_ivParent )
		{
			m_ivParent->removeChild(m_root);
			m_ivParent->unref();
		}
		m_root->unref();
    }
}

// Is the second child of the root the camera or light of the node type?
static bool hasTypeNode(SoSeparator *root)
{
    return root->getNumChildren() > 1 &&
		(root->getChild(1)->isOfType(SoCamera::getClassTypeId()) ||
		 root->getChild(1)->isOfType(SoLight::getClassTypeId()));
}

int Mle3dRole::setNodeType(int nodeType)
{
    if ( m_root == NULL )
    {
		m_root = new SoSeparator;
		m_root->ref();
		// The first child is always the transform.
		m_root->addChild(new SoTransform);

#if defined(MLE_REHEARSAL)
		// Default is to set picking on.
		g_pickRegistry.set(m_root,this);
#endif /* MLE_REHEARSAL */
    }
    else if ( nodeType == m_nodeType )
		return TRUE;
    else if ( hasTypeNode(m_root) )
    {
		// Remove only the node of the old type. The role keeps its root:
		// its parent, its child roles and its model are attached to it.
		m_root->removeChild(1);
    }
    m_nodeType = nodeType;

    switch (nodeType)
    { 
		case Mle3dNodeTypeProperty::CAMERA:
			m_root->insertChild(new SoPerspectiveCamera, 1);
			break;
		case Mle3dNodeTypeProperty::LIGHT:
			m_root->insertChild(new SoDirectionalLight, 1);
			break;
		case Mle3dNodeTypeProperty::TRANSFORM:
		case Mle3dNodeTypeProperty::GEOMETRY:
		case Mle3dNodeTypeProperty::BOUNDING_BOX:
		case Mle3dNodeTypeProperty::CLIPPING_PLANE:
		default:
			break;
    }

    return TRUE; 
}

int Mle3dRole::getNodeType(int &nodeType)
{
    nodeType = m_nodeType;
    return TRUE;
}


void
Mle3dRole::addChild(MleIv3dRoleInterface *child)
{
    MLE_ASSERT(m_root);
    MLE_ASSERT(child);
    MLE_ASSERT(m_root->getTypeId().isDerivedFrom(
		SoGroup::getClassTypeId()));

    ((SoGroup *)m_root)->addChild(child->getRoot());
    child->setIvParent(m_root);
}

// The carriers of a 3D role.

int
Mle3dRole::setTransform(const MlTransform &transform)
{
    int result=FALSE;
    if (m_root && m_root->getNumChildren() > 0)
    {
		SbMatrix ivmat;
		// Only filling in 3x4 of 4x4, so make it identity to start.
		ivmat.makeIdentity();
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 3; j++)
				ivmat[i][j] = mlScalarToFloat(transform[i][j]);
		}
		// First child is always transform.
		SoTransform *ivTransformNode = (SoTransform *) m_root->getChild(0);
		if (!ivTransformNode ||
			!ivTransformNode->isOfType(SoTransform::getClassTypeId()))
		{
			fprintf(stderr,"MleIv3dTransformCarrier::Error--first child isn't xform\n");
			return FALSE;
		}
		ivTransformNode->setMatrix(ivmat);
		result=TRUE;
    }
    return result;
}

int
Mle3dRole::getTransform(MlTransform &transform)
{ 
    int result=FALSE;
    if (m_root && m_root->getNumChildren() > 0)
    {
		SoTransform *ivTransformNode = (SoTransform *) m_root->getChild(0);
		if (!ivTransformNode ||
			!ivTransformNode->isOfType(SoTransform::getClassTypeId()))
		{
			fprintf(stderr,"MleIv3dTransformCarrier::Error--first child isn't xform\n");
			return FALSE;
		}
		SbVec3f translation = ivTransformNode->translation.getValue();
		MlVector3 mlTranslation(mlFloatToScalar(translation[0]), 
			mlFloatToScalar(translation[1]), 
			mlFloatToScalar(translation[2]));
		SbRotation rot = ivTransformNode->rotation.getValue();
		float q0, q1, q2, q3;
		rot.getValue(q0, q1, q2, q3);
		MlRotation mlRot(mlFloatToScalar(q0), mlFloatToScalar(q1), 
			 mlFloatToScalar(q2), mlFloatToScalar(q3));
		SbVec3f scale = ivTransformNode->scaleFactor.getValue();
		MlVector3 mlScaleFactor(mlFloatToScalar(scale[0]), 
			mlFloatToScalar(scale[1]), 
			mlFloatToScalar(scale[2]));
		SbRotation scaleOrientation = 
			ivTransformNode->scaleOrientation.getValue();
		scaleOrientation.getValue(q0, q1, q2, q3);
		MlRotation mlScaleOrientation(mlFloatToScalar(q0), 
			mlFloatToScalar(q1), 
			mlFloatToScalar(q2), 
			mlFloatToScalar(q3));
		SbVec3f center = ivTransformNode->center.getValue();
		MlVector3 mlCenter(mlFloatToScalar(center[0]), 
			mlFloatToScalar(center[1]), 
			mlFloatToScalar(center[2]));
		transform.setTransform(mlTranslation, mlRot, mlScaleFactor,
			mlScaleOrientation, mlCenter);
		result = TRUE;
	}
    return result;
}

// The media reference of a reference of a workprint, by the interface that
// it is asked for: NULL if there is none, or (in a workprint flavor, where
// a media reference knows its class) if it is not of that interface.
static MleMediaRef *loadMediaRef(MlMediaRef ref, const char *interfaceName)
{
    MleMediaRef *mediaRef = (MleMediaRef *) mlLoadMediaRef(ref, NULL);
#if defined(MLE_DIGITAL_WORKPRINT)
    if (mediaRef != NULL && ! mediaRef->isa(interfaceName))
    {
        delete mediaRef;
        return NULL;
    }
#endif /* MLE_DIGITAL_WORKPRINT */
    return mediaRef;
}

int
Mle3dRole::setModel(MlMediaRef model)
{ 
    int result=FALSE;
    
    if (m_root)
    {	
		// Remove only the old model: the root also has the transform, the
		// camera or light of the node type, and the child roles.
		int index = m_model ? m_root->findChild(m_model) : -1;
		if (index >= 0)
		    m_root->removeChild(index);
		m_model = NULL;

		// Load the new model.
		if (model != MLE_NO_MEDIA)
		{ 
			Mle3dModelMediaRefInterface* geometryMedia=
			    (Mle3dModelMediaRefInterface*)loadMediaRef(model,"Mle3dModelMediaRefInterface");
			
			if (geometryMedia)
			{
				SoNode* graph = (SoNode*)geometryMedia->read();
				if (graph)
				{
					// Add the model to the scene graph, before the child roles.
					m_root->insertChild(graph, hasTypeNode(m_root) ? 2 : 1);
					m_model = graph;
    
					result=TRUE;
				}
#ifdef MLE_REHEARSAL
				else
					fprintf(stderr,
					   "MleIv3dModelCarrier::Error -- Could not read model from MediaRef %s.\n",model);
#endif

				// The media reference is not kept.
				delete geometryMedia;
			}
#ifdef MLE_REHEARSAL
			else
			{
			    fprintf(stderr,
				    "MleIv3dModelCarrier::Error -- Could not read model "
				    "from MediaRef \"%s\" for actor \"%s\".\n",
				    model, getActor()->getName());
			}
#endif
		}
    }

    return result;
}

int
Mle3dRole::setColorMap(MlMediaRef colorMapMedia)
{
	int result = FALSE;

    if (colorMapMedia != MLE_NO_MEDIA)
    {
        void *colorMap = NULL;
        {
			Mle3dColorMapMediaRefInterface *mediaRef = 
              (Mle3dColorMapMediaRefInterface *)loadMediaRef(colorMapMedia,"Mle3dColorMapMediaRefInterface");

            if (mediaRef && (colorMap = mediaRef->read()))
            {
				// Do nothing for now.
            }

            // The media reference is not kept.
            delete mediaRef;
        }
            
        if (colorMap)
        {
			// Do nothing.
            result = TRUE;
        }
        else
            fprintf(stderr,"MleIv3dColorMapCarrier::Warning -- Could not load color map media\n");
    }

    return result;
}

int
Mle3dRole::setTextureMap(MlMediaRef textureMap)
{
	int result = FALSE;

    if (textureMap != MLE_NO_MEDIA)
    {
        SoTexture2* texture = NULL;
        Mle3dTextureMapMediaRefInterface* mediaRef = 
            (Mle3dTextureMapMediaRefInterface*)loadMediaRef(textureMap,"Mle3dTextureMapMediaRefInterface");
        if (mediaRef && (texture = (SoTexture2*)mediaRef->read()))
        { 
			// Do nothing now.
        }

        // The media reference is not kept.
        delete mediaRef;
    }

   return result;
}

void*
Mle3dRole::operator new(size_t tSize)
{
	void* p = mlMalloc(tSize);
	return p;
}

void*
Mle3dRole::operator new[](size_t tSize)
{
	void* p = mlMalloc(tSize);
	return p;
}

void
Mle3dRole::operator delete(void* p)
{
	mlFree(p);
}

void
Mle3dRole::operator delete[](void* p)
{
	mlFree(p);
}
