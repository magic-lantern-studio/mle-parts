# Overview

The parts of [Magic Lantern](https://github.com/magic-lantern-studio) are the building blocks that a title is made of: actors, their roles, the sets and stages that present them, the references to their media, and their properties.

The headers are those of [mle-parts](https://github.com/magic-lantern-studio/mle-parts) that the Linux (Open Inventor) builds install in `$MLE_ROOT/include/mle`. Include one as `#include "mle/MleIvStage.h"` (with `$MLE_ROOT/include` on the include path) and define the macros of your flavor. The actors, roles, sets, stage and media references are built as modules that are loaded at run time.

## Flavors

The parts are built in three flavors from the same headers and sources. These pages describe them once; where a flavor differs, the class or member says so.

| Flavor | Used for | Compile with | Modules in | Engine |
|--------|----------|--------------|------------|--------|
| runtime | playing a mastered title | `MLE_DIGITAL_PLAYPRINT` | `$MLE_ROOT/lib/runtime` | [runtime](https://magic-lantern-studio.github.io/mle-core-mlert/runtime/index.html) |
| rehearsal | the rehearsal player, which plays a title while it is being authored | `MLE_REHEARSAL`, `MLE_DIGITAL_WORKPRINT` | `$MLE_ROOT/lib/rehearsal` | [rehearsal](https://magic-lantern-studio.github.io/mle-core-mlert/rehearsal/index.html) |
| inventor | the Open Inventor version of the engine | `MLE_DIGITAL_WORKPRINT` | `$MLE_ROOT/lib/inventor` | [inventor](https://magic-lantern-studio.github.io/mle-core-mlert/inventor/index.html) |

A Debug build of a module has the postfix `d`.

The differences come down to these:

- **Declarations.** The rehearsal flavor adds the support for authoring: picking, the order of actors and the functions of the sets; manipulators, editing, snapping, viewers and draw order of the stage; and resolveEdit() of the actors. Each such declaration is marked, and they are listed together on the page [Rehearsal flavor only](rehearsal.html). The runtime and inventor flavors declare the same.
- **Behavior.** The inventor and rehearsal flavors read a workprint: they register the actor, set and stage classes and their members (`initClass()`), and check that a part has the interface it is asked for. The runtime flavor does neither.
- **Classes to check:** MleIvStage, Mle3dSet, Mle2dSet, Mle3dRole, Mle2dImgRole, Mle3dPickableCarrier and the role interfaces each have notes on how the flavors differ.

## Actors

| Header | Provides |
|--------|----------|
| MleEscapeActor.h, escapea.h | MleEscapeActor |
| Mle3dCameraActor.h, 3dcama.h | Mle3dCameraActor, a camera |
| Mle2dImageActor.h, 2dimga.h | the 2D image actor |

## Sets

| Header | Provides |
|--------|----------|
| Mle2dSet.h, iv2dset.h | Mle2dSet, a 2D set |
| Mle3dSet.h, iv3dset.h | Mle3dSet, a 3D set |
| MleIv3dSetInterface.h | MleIv3dSetInterface |
| Mle2dSetInterface.h, Mle3dSetInterface.h | the interfaces of 2D and 3D sets (installed with the roles) |

## Stage

| Header | Provides |
|--------|----------|
| MleIvStage.h, ivstage.h | MleIvStage, the Open Inventor stage |
| MleIvStageInterface.h | MleIvStageInterface |

## Roles

| Header | Provides |
|--------|----------|
| Mle2dRole.h, 2drole.h | the 2D role |
| Mle2dImageRole.h, 2dimgd.h | the 2D image role |
| MleIv3dRole.h, Mle3dRole.h | Mle3dRole, the Open Inventor 3D role |
| Mle2dRoleInterface.h, Mle2dImgRoleInterface.h, Mle3dRoleInterface.h, MleIv3dRoleInterface.h | the interfaces that actors use to talk to their roles |
| paletted.h | MlePaletteRole |
| 3danimd.h | Mle3dAnimationRole |

### Carriers

A role carrier carries the value of a property from an actor to its role. The carriers are in: 3danimrc.h, 3dbboxc.h, 3dcamarc.h, 3dcamc.h, 3dcamclc.h, 3dcamfvc.h, 3dcamtc.h, 3dcharrc.h, 3dcomapc.h, 3dgeomrc.h, 3dgeorwc.h, 3dltac.h, 3dltdc.h, 3dltic.h, 3dltsc.h, 3dlttc.h, 3dmatlrc.h, 3dmodelc.h, 3dnodetc.h, 3dpickc.h, 3drendc.h, 3drgeomc.h, 3drstylc.h, 3dscenec.h, 3dtexmpc.h, 3dtextrc.h, 3dtranrc.h, 3dtransc.h, Mle3dColorMapCarrier.h, Mle3dModelCarrier.h, Mle3dTextureMapCarrier.h, Mle3dTransformCarrier.h, Mle3dCameraCarrier.h.

## Media references

| Header | Provides |
|--------|----------|
| MleImageMediaRefInterface.h, Mle2dImageMediaRef.h, imagmref.h | images |
| Mle3dModelMediaRef.h, Mle3dModelMediaRefInterface.h, 3dmodelm.h | 3D models |
| Mle3dTextureMapMediaRef.h, Mle3dTextureMapMediaRefInterface.h, 3dtexmpm.h | texture maps |
| Mle3dColorMapMediaRef.h, Mle3dColorMapMediaRefInterface.h, 3dcomapm.h | color maps |

## Properties

The property headers are in: 3danimrp.h, 3dcamarp.h, 3dcamclp.h, 3dcamfvp.h, 3dcamtp.h, 3dcharrp.h, 3dcomapp.h, 3derotp.h, 3dgeomrp.h, 3dgeorwp.h, 3dltap.h, 3dltdp.h, 3dltip.h, 3dltsp.h, 3dlttp.h, 3dmatlrp.h, 3dmodelp.h, 3dnodetp.h, 3dnscalp.h, 3dpickp.h, 3dqrotp.h, 3drendp.h, 3drgeomp.h, 3drstylp.h, 3dscenep.h, 3dtexmpp.h, 3dtextrp.h, 3dtranfp.h, 3dtranlp.h, 3dtranrp.h, 3duscalp.h, myprop1p.h, myprop2p.h, myprop3p.h, propdef.h. propdef.h holds the common definitions, and myprop1p.h, myprop2p.h and myprop3p.h are examples.

## Unix manual pages

The same reference is available as section 3 manual pages: [download parts-man-pages.tar.gz](parts-man-pages.tar.gz). To read them:

~~~~{.sh}
mkdir -p parts-man && tar -xzf parts-man-pages.tar.gz -C parts-man
man -M "$PWD/parts-man" mle-parts   # the flavors and how they differ
man -M "$PWD/parts-man" MleIvStage
~~~~

## About these pages

The reference is generated from the headers as they are, including what only a Debug build (`MLE_DEBUG`) declares. Many declarations have no description yet. The BRender, DirectX, Qt and Windows parts, which the Linux builds don't install, are not included.
