TEMPLATE = subdirs

CONFIG += ordered

SUBDIRS = \
    Mle2dImageActor \
    Mle3dCameraActor \
    MleEscapeActor \
    Mle3dModelActor \
    Mle3dTransformActor

Mle2dImageActor.file = Mle2dImageActor/Mle2dImageActor.pro
Mle3dCameraActor.file = Mle3dCameraActor/Mle3dCameraActor.pro
MleEscapeActor.file = MleEscapeActor/MleEscapeActor.pro
Mle3dModelActor.file = Mle3dModelActor/Mle3dModelActor.pro
Mle3dTransformActor.file = Mle3dTransformActor/Mle3dTransformActor.pro
