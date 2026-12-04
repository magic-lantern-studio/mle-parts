/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file MleIv3dRoleInterface.h
 * @ingroup MleParts
 *
 * The interface of a 3D role of Inventor.
 */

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

#ifndef __MLE_IV3DROLEINTERFACE_H_
#define __MLE_IV3DROLEINTERFACE_H_

#include "mle/Mle3dRoleInterface.h"

class SoSeparator;
class SoGroup;

/**
 * @brief The interface of a 3D role of Inventor: what a 3D set and the
 * stage of Inventor ask of it.
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs.
 */
class MleIv3dRoleInterface : public Mle3dRoleInterface
{
    MLE_ROLE_INTERFACE_HEADER(MleIv3dRoleInterface, Mle3dRoleInterface);

  public:

    MleIv3dRoleInterface(MleActor *actor) : Mle3dRoleInterface(actor) {}

    virtual ~MleIv3dRoleInterface(void) {}

    /**
     * @brief The root of the scene graph of the role.
     */
    virtual SoSeparator *getRoot(void) const = 0;

    /**
     * @brief Add the scene graph of a child role under that of the role.
     */
    virtual void addChild(MleIv3dRoleInterface *child) = 0;

    /**
     * @brief Set the Inventor parent of the role (the root of its set, or
     * of its parent role), which the role holds a reference to.
     */
    virtual void setIvParent(SoGroup *parent) = 0;
};

#endif /* __MLE_IV3DROLEINTERFACE_H_ */
