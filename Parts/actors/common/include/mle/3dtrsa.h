/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file 3dtrsa.h
 * @ingroup MleParts
 *
 * This file defines the class for a Magic Lantern Translation,
 * Rotation, and Scale Actor.
 *
 * @author Mark S. Millard
 * @date May 1, 2003
 */

// COPYRIGHT_BEGIN
//
//  Copyright (C) 2000-2007  Wizzer Works
//
//  Wizzer Works makes available all content in this file ("Content").
//  Unless otherwise indicated below, the Content is provided to you
//  under the terms and conditions of the Common Public License Version 1.0
//  ("CPL"). A copy of the CPL is available at
//
//      http://opensource.org/licenses/cpl1.0.php
//
//  For purposes of the CPL, "Program" will mean the Content.
//
//  For information concerning this Makefile, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

#ifndef __MLE_3DTRSA_H_
#define __MLE_3DTRSA_H_


#include "mle/MleActor.h"
#include "mle/3dnodetp.h"
#include "mle/3derotp.h"
#include "mle/3dtranlp.h"
#include "mle/3dnscalp.h"


class Mle3dTRSActor : public MleActor
{
    MLE_ACTOR_HEADER(Mle3dTRSActor);
    
  public:

    static void getProperty(MleObject *object, const char *name, unsigned char **value); // value is an output parameter.
    static void setProperty(MleObject *object, const char *name, unsigned char *value); // value is an input parameter.

    Mle3dTRSActor();

    ~Mle3dTRSActor();

    void init();

    void update();

    static void behave(void* client);

#ifdef MLE_REHEARSAL
    void resolveEdit(const char *);
#endif
    
    // The member properties
    MLE_ACTOR_PROPERTY(Mle3dNodeTypeProperty, nodeType, getNodeTypeProperty, setNodeTypeProperty)
    MLE_ACTOR_PROPERTY(Mle3dTranslationProperty, translation, getTranslationProperty, setTranslationProperty)
    MLE_ACTOR_PROPERTY(Mle3dEulerAngleRotationProperty, rotation, getRotationProperty, setRotationProperty)
    MLE_ACTOR_PROPERTY(Mle3dNonuniformScaleProperty, scale, getScaleProperty, setScaleProperty)
};


#endif /* __MLE_3DTRSA_H_ */
