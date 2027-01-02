/** @defgroup MleParts Magic Lantern Parts */

/**
 * @file 3dmodela.h
 * @ingroup MleParts
 *
 * This file implements the actor for a Magic Lantern Model.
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

#include "mle/MleScheduler.h"
#include "mle/MleDirector.h"
#include "math/3dmath.h"
#include "mle/3dmodela.h"


MLE_ACTOR_SOURCE(Mle3dModelActor,MleActor);


Mle3dModelActor::Mle3dModelActor()
{ 
}

// initClass registers the class in a workprint flavor (rehearsal and inventor),
// where mlLoadDSO calls it.
#ifdef MLE_DIGITAL_WORKPRINT
void Mle3dModelActor::initClass()
{
  // Register parent actor's Members
  mleRegisterActorClass(Mle3dModelActor, MleActor);

  // Register the Property Members
  mleRegisterActorMember(Mle3dModelActor, position, MlVector3);
  mleRegisterActorMember(Mle3dModelActor, orientation, MlRotation);
  mleRegisterActorMember(Mle3dModelActor, scale, MlScalar);
  mleRegisterActorMember(Mle3dModelActor, model, MediaRef);
  mleRegisterActorMember(Mle3dModelActor, colorMap, MediaRef);
  mleRegisterActorMember(Mle3dModelActor, textureMap, MediaRef);

  //
  // Mark all the properties that belongs to the "transform" property
  // data set.
  //
  mleRegisterActorMemberDataset(Mle3dModelActor, position, MLE_PROP_DATASET_TRANSFORM);
  mleRegisterActorMemberDataset(Mle3dModelActor, orientation, MLE_PROP_DATASET_TRANSFORM);
  mleRegisterActorMemberDataset(Mle3dModelActor, scale, MLE_PROP_DATASET_TRANSFORM);
}
#endif /* MLE_DIGITAL_WORKPRINT */


#ifdef MLE_REHEARSAL
void Mle3dModelActor::resolveEdit(const char* property)
{ 
    if (property)
	{
		if (strcmp("position",property) == 0)
		{
			position.push(this);
		} else if (strcmp("orientation",property) == 0)
		{
			orientation.push(this);
		} else if (strcmp("scale",property) == 0)
		{
			scale.push(this);
		} else if ((strcmp("model",property) == 0) ||
			   (strcmp("colorMap",property) == 0) ||
			   (strcmp("textureMap",property) == 0))
		{
			model.push(this);
			colorMap.push(this);
			textureMap.push(this); 
		}
	} else
	{
		// Update all properties
		update();
    }
}
#endif /* MLE_REHEARSAL */


void  Mle3dModelActor::init()
{
    model.push(this);
    colorMap.push(this);
    textureMap.push(this);
    update();
}


void Mle3dModelActor::update()
{
    position.push(this);
    orientation.push(this);
    scale.push(this);
}


void Mle3dModelActor::getProperty(MleObject *object, const char *name, unsigned char **value)
{
    if (strcmp("position",name) == 0)
    {
        Mle3dTranslationProperty property = ((Mle3dModelActor *)object)->getPositionProperty();
        *((Mle3dTranslationProperty *)value) = property;
    } else if (strcmp("orientation",name) == 0)
    {
        Mle3dQuaternionRotationProperty property = ((Mle3dModelActor *)object)->getOrientationProperty();
        *((Mle3dQuaternionRotationProperty *)value) = property;
    } else if (strcmp("scale",name) == 0)
    {
        Mle3dUniformScaleProperty property = ((Mle3dModelActor *)object)->getScaleProperty();
        *((Mle3dUniformScaleProperty *)value) = property;
    } else if (strcmp("model",name) == 0)
    {
        Mle3dModelProperty property = ((Mle3dModelActor *)object)->getModelProperty();
        *((Mle3dModelProperty *)value) = property;
    } else if (strcmp("textureMap",name) == 0)
    {
        Mle3dTextureMapProperty property = ((Mle3dModelActor *)object)->getTextureMapProperty();
        *((Mle3dTextureMapProperty *)value) = property;
    } else if (strcmp("colorMap",name) == 0)
    {
        Mle3dColorMapProperty property = ((Mle3dModelActor *)object)->getColorMapProperty();
        *((Mle3dColorMapProperty *)value) = property;
    }
}


void Mle3dModelActor::setProperty(MleObject *object, const char *name, unsigned char *value)
{
    if (strcmp("position",name) == 0)
    {
        ((Mle3dModelActor *)object)->setPositionProperty(*((Mle3dTranslationProperty *)value));
    } else if (strcmp("orientation",name) == 0)
    {
        ((Mle3dModelActor *)object)->setOrientationProperty(*((Mle3dQuaternionRotationProperty *)value));
    } else if (strcmp("scale",name) == 0)
    {
        ((Mle3dModelActor *)object)->setScaleProperty(*((Mle3dUniformScaleProperty *)value));
    } else if (strcmp("model",name) == 0)
    {
        ((Mle3dModelActor *)object)->setModelProperty(*((Mle3dModelProperty *)value));
    } else if (strcmp("textureMap",name) == 0)
    {
        ((Mle3dModelActor *)object)->setTextureMapProperty(*((Mle3dTextureMapProperty *)value));
    } else if (strcmp("colorMap",name) == 0)
    {
        ((Mle3dModelActor *)object)->setColorMapProperty(*((Mle3dColorMapProperty *)value));
    }
}
