/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file 3dtransc.h
 * @ingroup MleParts
 *
 * This file contains the class for managing a transform on a Role.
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

#ifndef __MLE_3DTRANSC_H_
#define __MLE_3DTRANSC_H_

// Include Magic Lantern header files.
#include "mle/Mle3dRoleInterface.h"
#include "math/transfrm.h"

/**
 * @brief A 3D transform carrier.
 *
 * This class manages a transform on a 3D role. Each function returns
 * FALSE for no role and, in a workprint flavor, for a role that is not a
 * 3D role.
 *
 * The carrier is only a header: it forwards to the 3D role through
 * Mle3dRoleInterface, so that a part that uses it needs no library of the
 * roles.
 *
 * @see Mle3dRoleInterface
 */
class Mle3dTransformCarrier
{
  public:

    static int set(MleRole *role, MlTransform transform)
    {
        Mle3dRoleInterface *r = Mle3dRoleInterface::of(role);
        return r ? r->setTransform(transform) : FALSE;
    }

    static int get(MleRole *role, MlTransform &transform)
    {
        Mle3dRoleInterface *r = Mle3dRoleInterface::of(role);
        return r ? r->getTransform(transform) : FALSE;
    }
};

#endif /* __MLE_3DTRANSC_H_ */
