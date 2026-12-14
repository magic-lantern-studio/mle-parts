TEMPLATE = subdirs

CONFIG += ordered

SUBDIRS = \
    MleIv2dImgRole \
    MleIv2dRole \
    MleIv3dRole

MleIv2dImgRole.file = MleIv2dImgRole/MleIv2dImgRole.pro
MleIv2dRole.file = MleIv2dRole/MleIv2dRole.pro
MleIv3dRole.file = MleIv3dRole/MleIv3dRole.pro
