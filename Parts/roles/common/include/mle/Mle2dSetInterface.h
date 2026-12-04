/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file Mle2dSetInterface.h
 * @ingroup MleParts
 *
 * The interface of a 2D set.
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

#ifndef __MLE_2DSETINTERFACE_H_
#define __MLE_2DSETINTERFACE_H_

#include "mle/MleSet.h"
#include "math/scalar.h"

class MleRole;

/**
 * @brief The interface of a 2D set: what the stage asks of it. (A role
 * detaches itself from its set with MleSet::detach.)
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs.
 */
class Mle2dSetInterface : public MleSet
{
    MLE_SET_INTERFACE_HEADER(Mle2dSetInterface, MleSet);

  public:

    virtual ~Mle2dSetInterface(void) {}

#ifdef MLE_REHEARSAL
    /**
     * @brief Get the bounding box of the set.
     */
    virtual void getBounds(MlScalar min[3], MlScalar max[3]) = 0;

    /**
     * @brief The topmost role at a point of the stage, or NULL.
     */
    virtual MleRole *pickRole(int x, int y) = 0;
#endif /* MLE_REHEARSAL */
};

#endif /* __MLE_2DSETINTERFACE_H_ */
