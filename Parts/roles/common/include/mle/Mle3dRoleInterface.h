/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file Mle3dRoleInterface.h
 * @ingroup MleParts
 *
 * The interface of a 3D role.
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

#ifndef __MLE_3DROLEINTERFACE_H_
#define __MLE_3DROLEINTERFACE_H_

#include "mle/mlTypes.h"
#include "mle/MleRole.h"
#include "mle/MleMediaRef.h"

class MleActor;
class MlTransform;

/**
 * @brief The interface of a 3D role: what the carriers of a 3D role
 * (Mle3dTransformCarrier, Mle3dModelCarrier, Mle3dColorMapCarrier,
 * Mle3dTextureMapCarrier and Mle3dNodeTypeCarrier) do to it.
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs.
 */
class Mle3dRoleInterface : public MleRole
{
    MLE_ROLE_INTERFACE_HEADER(Mle3dRoleInterface, MleRole);

  public:

    Mle3dRoleInterface(MleActor *actor) : MleRole(actor) {}

    virtual ~Mle3dRoleInterface(void) {}

    // Each function returns TRUE on success, FALSE otherwise.

    virtual int setTransform(const MlTransform &transform) = 0;
    virtual int getTransform(MlTransform &transform) = 0;

    /**
     * @brief Replace the model of the role with the model of a media
     * reference, or remove it for MLE_NO_MEDIA.
     */
    virtual int setModel(MlMediaRef model) = 0;

    virtual int setColorMap(MlMediaRef colorMap) = 0;
    virtual int setTextureMap(MlMediaRef textureMap) = 0;

    // A 3D role that does not have what these functions set need not
    // implement them.

    /**
     * @brief Set the type of the node of the role, one of
     * Mle3dNodeTypeProperty::Mle3dNodeType.
     */
    virtual int setNodeType(int /*nodeType*/) { return FALSE; }
    virtual int getNodeType(int & /*nodeType*/) { return FALSE; }

    /**
     * @brief The 3D role of a role: NULL for no role and, in a workprint
     * flavor (where a role knows its class), for a role that is not a 3D
     * role. In the runtime flavor the role must be a 3D role.
     */
    static Mle3dRoleInterface *of(MleRole *role)
    {
        if (role == NULL)
            return NULL;
#if defined(MLE_DIGITAL_WORKPRINT)
        if (! role->isa("Mle3dRoleInterface"))
            return NULL;
#endif /* MLE_DIGITAL_WORKPRINT */
        return (Mle3dRoleInterface *) role;
    }
};

#endif /* __MLE_3DROLEINTERFACE_H_ */
