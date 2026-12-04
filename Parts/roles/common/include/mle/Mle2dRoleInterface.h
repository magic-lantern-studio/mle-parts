/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file Mle2dRoleInterface.h
 * @ingroup MleParts
 *
 * The interface of a 2D role.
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

#ifndef __MLE_2DROLEINTERFACE_H_
#define __MLE_2DROLEINTERFACE_H_

#include "mle/MleRole.h"
#include "math/scalar.h"

class MleActor;

/**
 * @brief The interface of a 2D role: what a 2D set and the stage ask of it.
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs.
 */
class Mle2dRoleInterface : public MleRole
{
    MLE_ROLE_INTERFACE_HEADER(Mle2dRoleInterface, MleRole);

  public:

    Mle2dRoleInterface(MleActor *actor)
      : MleRole(actor), m_prev(NULL), m_next(NULL) {}

    virtual ~Mle2dRoleInterface(void) {}

    /**
     * @brief Get the bounding box of the role, in stage coordinates.
     */
    virtual void getBounds(MlScalar min[2], MlScalar max[2]) = 0;

    /**
     * @brief Set the bounding box of the role, in stage coordinates.
     */
    virtual void setBounds(MlScalar min[2], MlScalar max[2]) = 0;

    /**
     * @brief Draw the role.
     */
    virtual void draw(void *data) = 0;

  protected:

    // The previous and the next role in the list of the roles of a 2D set,
    // which the set keeps (in drawing order).
    Mle2dRoleInterface *m_prev;
    Mle2dRoleInterface *m_next;

    friend class Mle2dSet;
};

#endif /* __MLE_2DROLEINTERFACE_H_ */
