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

// The libraries of the parts load, and their classes can be found the way a
// title finds them:
//
//  - in a workprint flavor (rehearsal, inventor), mlLoadDSO(class) finds the
//    initClass of the class, in the program (for the parts it is linked
//    with, as the rehearsal player is) or in "class.so" or "libclass.so" on
//    the search path, and calls it; the class is then in its registry;
//  - in the runtime flavor, the title's tables name the constructor of each
//    class (_mlCreate<class>), which must be in the library.

// Include system header files.
#include <dlfcn.h>
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Magic Lantern header files.
#include "mle/MleDsoLoader.h"
#include "mle/MleDso.h"
#ifdef MLE_DIGITAL_WORKPRINT
#include "mle/MleActorClass.h"
#include "mle/MleRoleClass.h"
#include "mle/MleSetClass.h"
#include "mle/MleStageClass.h"
#include "mle/MleMediaRefClass.h"
#endif

#include "fixtures.h"

// The loader of mlLoadDSO.
extern MleDSOLoader g_loader;

enum Kind { ACTOR, ROLE, SET, STAGE, MEDIAREF };

struct PartClass
{
    const char *className;  // the class
    const char *library;    // its library, without the postfix and ".so"
    Kind kind;
    bool linked;            // the program is linked with the library
    const char *creator;    // the mangled name of _mlCreate<class> (runtime)
};

static const PartClass kParts[] = {
    { "Mle3dRole", "Mle3dRole", ROLE, true, "_Z18_mlCreateMle3dRoleP8MleActor" },
    { "Mle2dImgRole", "Mle2dImgRole", ROLE, true,  "_Z21_mlCreateMle2dImgRoleP8MleActor" },
    { "Mle3dColorMapMediaRef", "Mle3dColorMapMediaRef", MEDIAREF, true, "_Z30_mlCreateMle3dColorMapMediaRefv" },
    { "Mle3dModelMediaRef", "Mle3dModelMediaRef", MEDIAREF, true, "_Z27_mlCreateMle3dModelMediaRefv" },
    { "Mle3dTextureMapMediaRef", "Mle3dTextureMapMediaRef", MEDIAREF, true, "_Z32_mlCreateMle3dTextureMapMediaRefv" },
    { "MleImageMediaRef", "MleImageMediaRef", MEDIAREF, true,  "_Z25_mlCreateMleImageMediaRefv" },
    { "Mle3dSet", "Mle3dSet", SET, true, "_Z17_mlCreateMle3dSetv" },
    { "Mle2dSet", "Mle2dSet", SET, true, "_Z17_mlCreateMle2dSetv" },
    { "MleIvStage", "MleIvStage", STAGE, true, "_Z19_mlCreateMleIvStagev" },
    { "Mle2dImgActor", "Mle2dImgActor", ACTOR, false, "_Z22_mlCreateMle2dImgActorv" },
    { "Mle3dCameraActor", "Mle3dCameraActor", ACTOR, false, "_Z25_mlCreateMle3dCameraActorv" },
    { "MleEscapeActor", "MleEscapeActor", ACTOR, false, "_Z23_mlCreateMleEscapeActorv" },
    { "Mle3dModelActor", "Mle3dModelActor", ACTOR, false, "_Z24_mlCreateMle3dModelActorv" },
    { "Mle3dTransformActor", "Mle3dTransformActor", ACTOR, false, "_Z28_mlCreateMle3dTransformActorv" },
    { "Mle3dPOSActor", "Mle3dPOSActor", ACTOR, false, "_Z22_mlCreateMle3dPOSActorv" },
    { "Mle3dTRSActor", "Mle3dTRSActor", ACTOR, false, "_Z22_mlCreateMle3dTRSActorv" },
};

static char *g_partsPath[] = { (char *)PARTS_LIB_DIR "/", NULL };

class PartModuleTest : public ::testing::TestWithParam<PartClass>
{
  protected:
    virtual void SetUp()
    {
        g_loader.setSearchList(g_partsPath);
    }
    virtual void TearDown()
    {
        g_loader.setSearchList(NULL);
    }
};

static std::string partName(const ::testing::TestParamInfo<PartClass> &info)
{
    return info.param.className;
}

// The library is there and loads, as mlLoadDSO loads it (RTLD_LAZY: a
// function of another part is found when it is called).
TEST_P(PartModuleTest, TheLibraryLoads)
{
    std::string path = partsLibraryPath(GetParam().library);
    void *handle = dlopen(path.c_str(), RTLD_LAZY);
    EXPECT_NE(nullptr, handle) << dlerror();
}

#ifdef MLE_DIGITAL_WORKPRINT

TEST_P(PartModuleTest, TheClassIsLoadedByItsName)
{
    const PartClass &part = GetParam();
    ASSERT_EQ(0, mlLoadDSO(part.className))
        << part.className << " was not found"
        << (part.linked ? " in the program" : " on the search path " PARTS_LIB_DIR);

    switch (part.kind)
    {
      case ACTOR:
        EXPECT_NE(nullptr, MleActorClass::find(part.className));
        break;
      case ROLE:
        EXPECT_NE(nullptr, MleRoleClass::find(part.className));
        break;
      case SET:
        EXPECT_NE(nullptr, MleSetClass::find(part.className));
        break;
      case STAGE:
        EXPECT_NE(nullptr, MleStageClass::find(part.className));
        break;
      case MEDIAREF:
        EXPECT_NE(nullptr, MleMediaRefClass::find(part.className));
        break;
    }
}

#else /* MLE_DIGITAL_PLAYPRINT */

TEST_P(PartModuleTest, TheConstructorOfTheClassIsInItsLibrary)
{
    const PartClass &part = GetParam();
    void *handle = part.linked ? dlopen(NULL, RTLD_LAZY)
        : dlopen(partsLibraryPath(part.library).c_str(), RTLD_LAZY);
    ASSERT_NE(nullptr, handle) << dlerror();
    EXPECT_NE(nullptr, dlsym(handle, part.creator)) << part.creator;
}

#endif /* MLE_DIGITAL_PLAYPRINT */

INSTANTIATE_TEST_SUITE_P(Parts, PartModuleTest, ::testing::ValuesIn(kParts), partName);
