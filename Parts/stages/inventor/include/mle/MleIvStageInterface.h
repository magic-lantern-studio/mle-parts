/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file MleIvStageInterface.h
 * @ingroup MleParts
 *
 * The interface of the stage of Inventor.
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

#ifndef __MLE_IVSTAGEINTERFACE_H_
#define __MLE_IVSTAGEINTERFACE_H_

#include "mle/MleStage.h"

class MleSet;
class SoCamera;

/**
 * @brief The interface of the stage of Inventor: what the sets of Inventor
 * ask of it, beyond MleStage (addSet and removeSet): in rehearsal, that
 * the camera of a set moved.
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs.
 */
class MleIvStageInterface : public MleStage
{
    MLE_STAGE_INTERFACE_HEADER(MleIvStageInterface, MleStage);

  public:

    virtual ~MleIvStageInterface(void) {}

#ifdef MLE_REHEARSAL
    /**
     * @brief Called by a set when its camera moves.
     *
     * @param set The set.
     * @param camera The Inventor camera of the set.
     */
    virtual void setCameraMoved(MleSet *set, SoCamera *camera) = 0;
#endif /* MLE_REHEARSAL */
};

#endif /* __MLE_IVSTAGEINTERFACE_H_ */
