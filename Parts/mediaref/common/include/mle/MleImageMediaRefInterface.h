/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file MleImageMediaRefInterface.h
 * @ingroup MleParts
 *
 * The interface of a 2D image media reference.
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

#ifndef __MLE_MLEIMAGEMEDIAREFINTERFACE_H_
#define __MLE_MLEIMAGEMEDIAREFINTERFACE_H_

#include "mle/MleMediaRef.h"
#include "mle/mlTypes.h"

#include <FreeImage.h>

/**
 * @brief The interface of a 2D image media reference.
 *
 * What the roles and carriers ask of a 2D image media reference. It is only a
 * header: a part that uses it needs no library of the media reference, which
 * is made by the class that the workprint names (mlLoadMediaRef). A media
 * reference of another class implements it by deriving from it.
 */
class MleImageMediaRefInterface : public MleMediaRef
{
    MLE_MEDIAREF_INTERFACE_HEADER(MleImageMediaRefInterface, MleMediaRef);

  public:

    virtual ~MleImageMediaRefInterface(void) {}

    /**
     * @brief Read the image.
     *
     * @param image Set to the image that was read, or to NULL.
     *
     * @return TRUE if the image was read.
     */
    virtual MlBoolean read(FIBITMAP *&image) = 0;
};

#endif /* __MLE_MLEIMAGEMEDIAREFINTERFACE_H_ */
