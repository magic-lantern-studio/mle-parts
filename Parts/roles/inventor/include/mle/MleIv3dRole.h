/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file MleIv3dRole.h
 * @ingroup MleParts
 *
 * This file contains the class for a 3D Role targeting the Inventor
 * platform.
 */

// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2003-2025 Wizzer Works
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

#ifndef __MLE_IV3DROLE_H_
#define __MLE_IV3DROLE_H_

// Include Inventor header files. */
#include <Inventor/nodes/SoGroup.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoTransform.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoDirectionalLight.h>

// Include Magic Lantern header files.
#include "mle/mlTypes.h"

// Include Magic Lantern Player header files.
#include "mle/MleRole.h"
#include "mle/MleIv3dRoleInterface.h"

// Include Magic Lantern parts header files.
#include "mle/3dnodetp.h"
#include "mle/Mle3dRole.h"



class SoSeparator;
class MlTransform;


class MLE_3DROLE_API Mle3dRole : public MleIv3dRoleInterface
{
    MLE_ROLE_HEADER(Mle3dRole);

  public:

    Mle3dRole(MleActor *actor, 
		int nodeType = Mle3dNodeTypeProperty::GEOMETRY);

    virtual ~Mle3dRole();

    virtual void init() { /* Do nothing extra. */ }
    
    virtual void addChild(MleIv3dRoleInterface *child);

    virtual SoSeparator *getRoot(void) const { return m_root; }

    // The functions of the carriers of a 3D role (Mle3dRoleInterface).
    virtual int setTransform(const MlTransform &transform);
    virtual int getTransform(MlTransform &transform);
    virtual int setModel(MlMediaRef model);
    virtual int setColorMap(MlMediaRef colorMap);
    virtual int setTextureMap(MlMediaRef textureMap);
    virtual int setNodeType(int nodeType);
    virtual int getNodeType(int &nodeType);

    // Our inventor parent, set by Set or by the parent role, used for
    // removing our scenegraph from it on destruction. NULL if we have none.
    SoGroup *m_ivParent;

    // The role holds a reference to its parent, so that a role deleted
    // after its set (or its parent role) can still remove itself from it.
    virtual void setIvParent(SoGroup *p)
    {
        if (p) p->ref();
        if (m_ivParent) m_ivParent->unref();
        m_ivParent = p;
    }
    
    /**
     * Override operator new.
     *
     * @param tSize The size, in bytes, to allocate.
     */
    void* operator new(size_t tSize);

    /**
     * Override operator new array.
     *
     * @param tSize The size, in bytes, to allocate.
     */
    void* operator new[](size_t tSize);

    /**
     * Override operator delete.
     *
     * @param p A pointer to the memory to delete.
     */
    void operator delete(void* p);

    /**
     * Override operator delete array.
     *
     * @param p A pointer to the memory to delete.
     */
    void operator delete[](void* p);

  protected:

	// The root of the scenegraph of the role, which the role holds a
	// reference to.
	SoSeparator *m_root;

	// The type of the node, one of Mle3dNodeTypeProperty::Mle3dNodeType.
	int m_nodeType;

	// The model, a child of the root. NULL if there is none.
	SoNode *m_model;
};

#endif /* __MLE_IV3DROLE_H_ */
