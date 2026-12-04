/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file Mle2dImgRoleInterface.h
 * @ingroup MleParts
 *
 * The interface of a 2D image role.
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

#ifndef __MLE_2DIMGROLEINTERFACE_H_
#define __MLE_2DIMGROLEINTERFACE_H_

#include "mle/mlTypes.h"
#include "math/vector.h"
#include "mle/MleMediaRef.h"
#include "mle/2drole.h"

class MleActor;

/**
 * @brief The interface of a 2D image role: what the 2D image actor
 * (Mle2dImgActor) asks of it.
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs. (It is a 2D
 * role, whose library only the image role links.)
 */
class Mle2dImgRoleInterface : public Mle2dRole
{
    MLE_ROLE_INTERFACE_HEADER(Mle2dImgRoleInterface, Mle2dRole);

  public:

    Mle2dImgRoleInterface(MleActor *actor) : Mle2dRole(actor) {}

    virtual ~Mle2dImgRoleInterface(void) {}

    /**
     * @brief Update the position where the image is drawn, in screen
     * coordinates; the lower left is the image origin.
     */
    virtual void screenLocation(MlVector2 &pos) = 0;

    /**
     * @brief Read an image from a media reference of the workprint.
     */
    virtual void load(MlMediaRef img) = 0;

    /**
     * @brief Read an image from a media reference.
     */
    virtual void load(MleMediaRef *img) = 0;

    /**
     * @brief Display the image (TRUE) or not (FALSE).
     */
    virtual void display(int state) = 0;
};

#endif /* __MLE_2DIMGROLEINTERFACE_H_ */
