/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file 3dnodetc.h
 * @ingroup MleParts
 *
 * This file contains the class for setting a node type on a Role.
 *
 * @author Mark S. Millard
 * @date May 1, 2003
 */

// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2017 Wizzer Works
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

#ifndef __MLE_3DNODETC_H_
#define __MLE_3DNODETC_H_


// Include Magic Lantern header files.
#include "mle/Mle3dRoleInterface.h"

/**
 * @brief 3d Node Type property carrier.
 *
 * This sets the node type on a 3D role. Each function returns FALSE for no
 * role, for a 3D role that has no node types and, in a workprint flavor, for
 * a role that is not a 3D role.
 *
 * The carrier is only a header: it forwards to the 3D role through
 * Mle3dRoleInterface, so that a part that uses it needs no library of the
 * roles.
 *
 * @see Mle3dRoleInterface
 */
class Mle3dNodeTypeCarrier 
{
   public:

    static int set(MleRole *role, int nodeType)
    {
        Mle3dRoleInterface *r = Mle3dRoleInterface::of(role);
        return r ? r->setNodeType(nodeType) : FALSE;
    }

    static int get(MleRole *role, int& nodeType)
    {
        Mle3dRoleInterface *r = Mle3dRoleInterface::of(role);
        return r ? r->getNodeType(nodeType) : FALSE;
    }
};

#endif /* __MLE_3DNODETC_H_ */
