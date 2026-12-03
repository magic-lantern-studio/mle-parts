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

#ifndef __PARTS_FIXTURES_H_
#define __PARTS_FIXTURES_H_

// Include system header files.
#include <signal.h>
#include <unistd.h>
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Magic Lantern header files.
#include "mle/MleDirector.h"
#include "mle/MleScheduler.h"
#include "mle/MleEventDispatcher.h"

/**
 * Makes the title elements that a title makes (a MleDirector, with its
 * scheduler and event dispatcher) before each test, and destroys them after
 * it, so that g_theTitle and the phase globals are not left dangling.
 */
class DirectorTest : public ::testing::Test
{
  protected:
    virtual void SetUp();
    virtual void TearDown();

    MleDirector *m_director;
};

/**
 * How a child process ended.
 */
// The status of a child whose function threw an exception.
class MleIvStage;

/**
 * A title with its stage (an MleIvStage of 640 x 480, which opens a window;
 * offscreen in rehearsal), for the tests that need one. These tests need a
 * display (Xvfb in CI); their fixtures are named ...DisplayTest, so that
 * "ctest -E Display" leaves them out.
 */
class StageTest : public DirectorTest
{
  protected:
    MleIvStage *m_stage;

    virtual void SetUp();
    virtual void TearDown();
};

const int kChildThrew = 125;

struct ChildResult
{
    bool exited;     // ended by itself, with status "code"
    int code;
    int signal;      // killed by this signal (SIGALRM when it did not end in time)
};

/**
 * Runs a function in a forked child process, with core dumps off and a time
 * limit, so that a test can check that code does not crash or loop for ever.
 * The function ends the child normally when it returns.
 */
ChildResult runInChild(void (*fn)(void), unsigned int seconds = 5);

/**
 * The bytes of the heap that are allocated now, to see that memory that was
 * made is given back. Chunks that were freed are kept by malloc for reuse and
 * may count as allocated, so the number moves by a few kilobytes without a
 * leak: a test makes enough of what it checks that a leak is far more than
 * kHeapNoise. A sanitizer replaces malloc and the number does not change, so
 * there the check passes and the sanitizer reports a leak itself.
 */
size_t heapBytesInUse();

/** The growth of the heap since heapBytesInUse() was read as "before". */
long heapGrowthSince(size_t before);

/** A growth of the heap that is not a leak (see heapBytesInUse). */
const long kHeapNoise = 16384;

/**
 * The path of the installed library "name" of the parts of the flavor that
 * is tested: PARTS_LIB_DIR/name.so, with the postfix d in a Debug build
 * (Mle3dRoled.so).
 */
std::string partsLibraryPath(const char *name);

#ifdef MLE_DIGITAL_WORKPRINT
/**
 * Makes mlLoadMediaRef find the media references of the test workprint
 * (media/TestMedia.dwp), as a title does: the title sets the workprint, or in
 * rehearsal the player gives it for each request. Sets PARTS_TEST_MEDIA, which
 * the file names of the workprint use, and registers the classes of the media
 * references.
 */
void openTestWorkprint();

/** Undoes openTestWorkprint. */
void closeTestWorkprint();
#endif /* MLE_DIGITAL_WORKPRINT */

#endif /* __PARTS_FIXTURES_H_ */
