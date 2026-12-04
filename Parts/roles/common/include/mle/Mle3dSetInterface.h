/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file Mle3dSetInterface.h
 * @ingroup MleParts
 *
 * The interface of a 3D set.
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

#ifndef __MLE_3DSETINTERFACE_H_
#define __MLE_3DSETINTERFACE_H_

#include "mle/MleSet.h"
#include "math/scalar.h"

class MlVector3;
class MlRotation;
class MlTransform;

/**
 * @brief The interface of a 3D set: its camera, which the camera carrier
 * (Mle3dCameraCarrier) and the actors use.
 *
 * It is only a header: a part that uses it needs no library of the part
 * that implements it (a virtual function needs no symbol to be linked), so
 * that the parts can be loaded in any order as DSOs or DLLs.
 */
class Mle3dSetInterface : public MleSet
{
    MLE_SET_INTERFACE_HEADER(Mle3dSetInterface, MleSet);

  public:

    virtual ~Mle3dSetInterface(void) {}

    // Each set function returns 0 on success.

    virtual int setCameraTransform(MlTransform *t) = 0;
    virtual void getCameraTransform(MlTransform *t) = 0;

    virtual int setCameraPosition(const MlVector3 *position) = 0;
    virtual void getCameraPosition(MlVector3 *position) = 0;

    virtual int setCameraOrientation(const MlRotation *orientation) = 0;
    virtual void getCameraOrientation(MlRotation *orientation) = 0;

    virtual int setCameraNearClipping(MlScalar nearPlane) = 0;
    virtual MlScalar getCameraNearClipping(void) = 0;

    virtual int setCameraFarClipping(MlScalar farPlane) = 0;
    virtual MlScalar getCameraFarClipping(void) = 0;

    /**
     * @brief Set the aspect ratio of the camera; zero means the aspect
     * ratio of the stage.
     */
    virtual int setCameraAspect(MlScalar aspect) = 0;
    virtual MlScalar getCameraAspect(void) = 0;

    /**
     * @brief Make the camera a perspective camera with a field of view
     * (the height angle, in radians), with the state of the camera before.
     */
    virtual int setCameraPerspectiveFieldOfView(MlScalar fov) = 0;

    /**
     * @brief The field of view of a perspective camera, or zero for an
     * orthographic camera.
     */
    virtual MlScalar getCameraPerspectiveFieldOfView(void) = 0;

    /**
     * @brief Make the camera an orthographic camera with a view height,
     * with the state of the camera before.
     */
    virtual int setCameraOrthographicViewHeight(MlScalar height) = 0;

    /**
     * @brief The view height of an orthographic camera, or zero for a
     * perspective camera.
     */
    virtual MlScalar getCameraOrthographicViewHeight(void) = 0;

    /**
     * @brief The 3D set of a set: NULL for no set and, in a workprint flavor
     * (where a set knows its class), for a set that is not a 3D set. In the
     * runtime flavor the set must be a 3D set.
     */
    static Mle3dSetInterface *of(MleSet *set)
    {
        if (set == NULL)
            return NULL;
#if defined(MLE_DIGITAL_WORKPRINT)
        if (! set->isa("Mle3dSetInterface"))
            return NULL;
#endif /* MLE_DIGITAL_WORKPRINT */
        return (Mle3dSetInterface *) set;
    }
};

#endif /* __MLE_3DSETINTERFACE_H_ */
