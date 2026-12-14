TARGET = mleprops

SOURCES += \
    main.cpp

HEADERS += \
    $$PWD/../../common/include/mle/3danimrp.h \
    $$PWD/../../common/include/mle/3dcamarp.h \
    $$PWD/../../common/include/mle/3dcamclp.h \
    $$PWD/../../common/include/mle/3dcamfvp.h \
    $$PWD/../../common/include/mle/3dcamtp.h \
    $$PWD/../../common/include/mle/3dcharrp.h \
    $$PWD/../../common/include/mle/3dcomapp.h \
    $$PWD/../../common/include/mle/3derotp.h \
    $$PWD/../../common/include/mle/3dgeomrp.h \
    $$PWD/../../common/include/mle/3dgeorwp.h \
    $$PWD/../../common/include/mle/3dltap.h \
    $$PWD/../../common/include/mle/3dltdp.h \
    $$PWD/../../common/include/mle/3dltip.h \
    $$PWD/../../common/include/mle/3dltsp.h \
    $$PWD/../../common/include/mle/3dlttp.h \
    $$PWD/../../common/include/mle/3dmatlrp.h \
    $$PWD/../../common/include/mle/3dmodelp.h \
    $$PWD/../../common/include/mle/3dnodetp.h \
    $$PWD/../../common/include/mle/3dnscalp.h \
    $$PWD/../../common/include/mle/3dpickp.h \
    $$PWD/../../common/include/mle/3dqrotp.h \
    $$PWD/../../common/include/mle/3drendp.h \
    $$PWD/../../common/include/mle/3drgeomp.h \
    $$PWD/../../common/include/mle/3drstylp.h \
    $$PWD/../../common/include/mle/3dscenep.h \
    $$PWD/../../common/include/mle/3dtexmpp.h \
    $$PWD/../../common/include/mle/3dtextrp.h \
    $$PWD/../../common/include/mle/3dtranfp.h \
    $$PWD/../../common/include/mle/3dtranlp.h \
    $$PWD/../../common/include/mle/3dtranrp.h \
    $$PWD/../../common/include/mle/3duscalp.h \
    $$PWD/../../common/include/mle/myprop1p.h \
    $$PWD/../../common/include/mle/myprop2p.h \
    $$PWD/../../common/include/mle/myprop3p.h \
    $$PWD/../../common/include/mle/propdef.h

WORKPRINTS = \
    $$PWD/../../workprints/Mle3dCameraFieldOfViewProperty.wpp \
    $$PWD/../../workprints/Mle3dCameraTypeProperty.wpp \
    $$PWD/../../workprints/Mle3dCharacterRegistryProperty.wpp \
    $$PWD/../../workprints/Mle3dColorMapProperty.wpp \
    $$PWD/../../workprints/Mle3dEulerAngleRotationProperty.wpp \
    $$PWD/../../workprints/Mle3dGeometryRegistryProperty.wpp \
    $$PWD/../../workprints/Mle3dGeometryRegistryWebProperty.wpp \
    $$PWD/../../workprints/Mle3dLightAngleProperty.wpp \
    $$PWD/../../workprints/Mle3dLightDropOffRateProperty.wpp \
    $$PWD/../../workprints/Mle3dLightIntensityProperty.wpp \
    $$PWD/../../workprints/Mle3dLightSwitchProperty.wpp \
    $$PWD/../../workprints/Mle3dLightTypeProperty.wpp \
    $$PWD/../../workprints/Mle3dMaterialRegistryProperty.wpp \
    $$PWD/../../workprints/Mle3dModelProperty.wpp \
    $$PWD/../../workprints/Mle3dNodeTypeProperty.wpp \
    $$PWD/../../workprints/Mle3dNonuniformScaleProperty.wpp \
    $$PWD/../../workprints/Mle3dOrientationProperty.wpp \
    $$PWD/../../workprints/Mle3dPickableProperty.wpp \
    $$PWD/../../workprints/Mle3dPositionProperty.wpp \
    $$PWD/../../workprints/Mle3dQuaternionRotationProperty.wpp \
    $$PWD/../../workprints/Mle3dRehearsalGeometryProperty.wpp \
    $$PWD/../../workprints/Mle3dRenderProperty.wpp \
    $$PWD/../../workprints/Mle3dRenderStyleProperty.wpp \
    $$PWD/../../workprints/Mle3dSceneGraphProperty.wpp \
    $$PWD/../../workprints/Mle3dTextureMapProperty.wpp \
    $$PWD/../../workprints/Mle3dTextureRegistryProperty.wpp \
    $$PWD/../../workprints/Mle3dTransformProperty.wpp \
    $$PWD/../../workprints/Mle3dTranslationProperty.wpp \
    $$PWD/../../workprints/Mle3dUniformScaleProperty.wpp \
    $$PWD/../../workprints/Mle3dAnimationRegistryProperty.wpp \
    $$PWD/../../workprints/Mle3dCameraAspectRatioProperty.wpp \
    $$PWD/../../workprints/Mle3dCameraClippingProperty.wpp

# MLE_ROOT, /opt/MagicLantern if not set, takes the install.
MLE_ROOT = $$(MLE_ROOT)
isEmpty(MLE_ROOT): MLE_ROOT = /opt/MagicLantern

# Default rules for deployment.
unix {
    headers.path = $$MLE_ROOT/include/mle
    headers.files = $$HEADERS
    workprints.path = $$MLE_ROOT/include/workprints
    workprints.files = $$WORKPRINTS
    INSTALLS += headers workprints
}
