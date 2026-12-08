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

#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/wait.h>

#include <malloc.h>

#ifdef MLE_DIGITAL_WORKPRINT
#include <stdlib.h>
#include "mle/DwpInput.h"
#include "mle/DwpItem.h"
#include "mle/DwpLoad.h"
#include "mle/imagmref.h"
#include "mle/3dmodelm.h"
#include "mle/3dcomapm.h"
#include "mle/3dtexmpm.h"
#include "mle/MleLoader.h"
#include "mle/DwpFinder.h"
#include "mle/DwpMediaRef.h"
#endif /* MLE_DIGITAL_WORKPRINT */

#include "fixtures.h"
// After gtest: it includes Xlib, whose macros (None, Bool) gtest also uses.
#include "mle/ivstage.h"

void DirectorTest::SetUp()
{
    m_director = new MleDirector();
    memset(m_director, 0, sizeof(MleDirector));
    m_director->m_quit = FALSE;
    // As a title does: init makes the six phases and sets the global
    // phase handles.
    m_director->m_theScheduler = new MleScheduler();
    m_director->m_theScheduler->init();
    m_director->m_theEventMgr = new MleEventDispatcher();
    g_theTitle = m_director;
}

void DirectorTest::TearDown()
{
    delete m_director->m_theEventMgr;
    delete m_director->m_theScheduler;
    delete m_director;
    g_theTitle = NULL;
    g_theActorPhase = g_thePostActorPhase = g_thePreRolePhase = NULL;
    g_theRolePhase = g_theSetPhase = g_theStagePhase = NULL;
}


void StageTest::SetUp()
{
    DirectorTest::SetUp();
    m_stage = new MleIvStage;
#if defined(MLE_REHEARSAL)
    // A rehearsal stage is made in init, after it is configured.
    m_stage->setOffscreen(TRUE);
    m_stage->init();
#endif
}

void StageTest::TearDown()
{
    delete m_stage;
    DirectorTest::TearDown();
}


ChildResult runInChild(void (*fn)(void), unsigned int seconds)
{
    ChildResult result = { false, -1, 0 };
    fflush(stdout);
    fflush(stderr);
    pid_t pid = fork();
    if (pid < 0)
        return result;
    if (pid == 0)
    {
        // A crash must end at once and not leave a core file.
        struct rlimit noCore = { 0, 0 };
        setrlimit(RLIMIT_CORE, &noCore);
        alarm(seconds);
        // An exception must not go back to the test in the child.
        try
        {
            fn();
        }
        catch (...)
        {
            fflush(stdout);
            _exit(kChildThrew);
        }
        fflush(stdout);
        _exit(0);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
    {
        result.exited = true;
        result.code = WEXITSTATUS(status);
    }
    else if (WIFSIGNALED(status))
        result.signal = WTERMSIG(status);
    return result;
}


size_t heapBytesInUse()
{
    return mallinfo2().uordblks;
}


long heapGrowthSince(size_t before)
{
    return (long)heapBytesInUse() - (long)before;
}

std::string partsLibraryPath(const char *name)
{
    return std::string(PARTS_LIB_DIR) + "/" + name + PARTS_POSTFIX + ".so";
}


#ifdef MLE_DIGITAL_WORKPRINT

static MleDwpItem *readTestWorkprint()
{
    std::string path = std::string(PARTS_TEST_MEDIA) + "/TestMedia.dwp";
    MleDwpInput in;
    if (in.openFile((char *)path.c_str()) != 0)
        return NULL;
    return MleDwpItem::readAll(&in);
}

static MleDwpItem *g_testWorkprint = NULL;

// The Runtime Engine has no loader of its own: the title of the tests has one
// for media references, which are all that the parts load by name.
static MleDwpMediaRef *getTestMediaRef(const char *name)
{
    if (g_testWorkprint == NULL)
        return NULL;
#if defined(_WINDOWS)
    MleDwpFinder finder("MleDwpMediaRef", name, 0);
#else
    MleDwpFinder finder(MleDwpMediaRef::typeId, name, 0);
#endif
    return (MleDwpMediaRef *)finder.find(g_testWorkprint);
}

static const MleLoader g_testLoader = {
    NULL, NULL, NULL, NULL, getTestMediaRef, NULL, NULL, NULL };

void openTestWorkprint()
{
    setenv("PARTS_TEST_MEDIA", PARTS_TEST_MEDIA, 1);
    MleImageMediaRef::initClass();
    Mle3dModelMediaRef::initClass();
    Mle3dColorMapMediaRef::initClass();
    Mle3dTextureMapMediaRef::initClass();
    g_testWorkprint = readTestWorkprint();
    mlSetLoader(&g_testLoader);
}

void closeTestWorkprint()
{
    mlSetLoader(NULL);
    delete g_testWorkprint;
    g_testWorkprint = NULL;
}

#endif /* MLE_DIGITAL_WORKPRINT */
