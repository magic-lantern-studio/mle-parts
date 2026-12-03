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

// The tables of a runtime title with no Actor, Role, Set, Group, Scene or
// Media Reference class and no playprint: the symbols that libmlert of the
// runtime flavor needs from a title. Each table has only the entry that ends
// it, and the lengths (made only in a Debug title) count that entry.

// Include system header files.
#include <stddef.h>

// Include Magic Lantern Runtime Engine header files.
#include "mle/mlTypes.h"
#include "mle/MleActor.h"
#include "mle/MleRole.h"
#include "mle/MleSet.h"
#include "mle/MleGroup.h"
#include "mle/MleScene.h"
#include "mle/MleMediaRef.h"
#include "mle/MleTables.h"

MleRTPropertyEntry mlRTActorProperties[] = { { NULL } };
MleRTPropertyEntry mlRTSetProperties[] = { { NULL } };
MleRTActorClassEntry mlRTActorClass[] = { { NULL } };
MleRTRoleClassEntry mlRTRoleClass[] = { { NULL } };
MleRTSetClassEntry mlRTSetClass[] = { { NULL } };
MleRTSetEntry mlRTSet[] = { { NULL } };
MleRTGroupClassEntry mlRTGroupClass[] = { { NULL } };
MleRTSceneClassEntry mlRTSceneClass[] = { { NULL } };
MleRTMediaRefEntry mlRTMediaRef[] = { { NULL } };

// The table of contents of the playprint (there is none).
int MleRTSetChunk[] = { -1 };
int MleRTGroupChunk[] = { -1 };
int MleRTSceneChunk[] = { -1 };
int MleDppBootScene = -1;

#if defined(MLE_DEBUG)
int mlRTActorPropertyLength = 1;
int mlRTSetPropertyLength = 1;
int mlRTActorClassLength = 1;
int mlRTRoleClassLength = 1;
int mlRTSetClassLength = 1;
int mlRTSetLength = 1;
int mlRTGroupClassLength = 1;
int mlRTSceneClassLength = 1;
int mlRTMediaRefLength = 1;
#endif /* MLE_DEBUG */
