/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file MleIv3dSetInterface.h
 * @ingroup MleParts
 *
 * The interface of a 3D set of Inventor.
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

#ifndef __MLE_IV3DSETINTERFACE_H_
#define __MLE_IV3DSETINTERFACE_H_

#include "mle/Mle3dSetInterface.h"

class SoSeparator;
class SoCamera;
class SoPath;
class SbVec2s;

/**
 * @brief The interface of a 3D set of Inventor: what the stage of Inventor
 * asks of it.
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs.
 */
class MleIv3dSetInterface : public Mle3dSetInterface
{
    MLE_SET_INTERFACE_HEADER(MleIv3dSetInterface, Mle3dSetInterface);

  public:

    virtual ~MleIv3dSetInterface(void) {}

    /**
     * @brief The root of the scene graph of the set.
     */
    virtual SoSeparator *getRoot(void) const = 0;

    /**
     * @brief The camera of the set (perspective or orthographic).
     */
    virtual SoCamera *getCamera(void) const = 0;

#ifdef MLE_REHEARSAL
    /**
     * @brief The path to what is picked at a point of the stage, or NULL.
     * The caller owns the path.
     */
    virtual SoPath *getPickPath(const SbVec2s &point) = 0;
#endif /* MLE_REHEARSAL */
};

#endif /* __MLE_IV3DSETINTERFACE_H_ */
