/*
 * MleShutdownCallbackTest.java
 */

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
//  For information concerning this file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

// Declare package.
package com.wizzer.mle.parts.unittest;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.MleRuntimeException;
import com.wizzer.mle.runtime.core.MleStage;
import com.wizzer.mle.runtime.event.IMleEventCallback;
import com.wizzer.mle.runtime.event.MleEvent;
import com.wizzer.mle.runtime.event.MleEventManager;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.MleShutdownCallback;

/**
 * This class is a unit test for com.wizzer.mle.parts.MleShutdownCallback.
 * <p>
 * The callback disposes of the stage and sets the exit status of the event
 * manager. The tests install a stage that records the call to dispose.
 * </p>
 */
public class MleShutdownCallbackTest extends TestCase
{
    // A stage that records that it was disposed, and can fail to dispose.
    private static class TestStage extends MleStage
    {
        int m_disposed = 0;
        boolean m_fail = false;

        TestStage()
        {
            super();
            // The singleton is protected, so a subclass can install itself.
            g_theStage = this;
        }

        static void reset()
        {
            g_theStage = null;
        }

        public void dispose() throws MleRuntimeException
        {
            m_disposed++;
            if (m_fail)
                throw new MleRuntimeException("can not dispose");
        }
    }

    private TestStage m_stage;

    protected void setUp()
    {
        m_stage = new TestStage();
        MleEventManager.setExitStatus(false);
    }

    protected void tearDown()
    {
        // Remove the test stage, so that other tests get a new one.
        TestStage.reset();
        MleEventManager.setExitStatus(false);
    }

    /**
     * Test that the callback is an event callback.
     */
    public void testIsAnEventCallback()
    {
        MleShutdownCallback callback = new MleShutdownCallback();
        assertTrue(callback instanceof IMleEventCallback);
    }

    /**
     * Test that a new callback is not enabled until it is asked to be.
     */
    public void testEnable()
    {
        MleShutdownCallback callback = new MleShutdownCallback();
        assertFalse(callback.isEnabled());
        callback.enable(true);
        assertTrue(callback.isEnabled());
        callback.enable(false);
        assertFalse(callback.isEnabled());
    }

    /**
     * Test dispatching the event. The stage is disposed, the exit status is
     * set, and the callback reports success.
     */
    public void testDispatch()
    {
        assertFalse(MleEventManager.okToExit());
        MleShutdownCallback callback = new MleShutdownCallback();
        MleEvent event = new MleEvent(this, 1);
        assertTrue(callback.dispatch(event, null));
        assertEquals(1, m_stage.m_disposed);
        assertTrue(MleEventManager.okToExit());
    }

    /**
     * Test that the client data does not matter.
     */
    public void testDispatchWithClientData()
    {
        MleShutdownCallback callback = new MleShutdownCallback();
        assertTrue(callback.dispatch(new MleEvent(this, 2), "client data"));
        assertEquals(1, m_stage.m_disposed);
    }

    /**
     * Test dispatching when the stage can not be disposed. The callback
     * reports failure, and the exit status is not set.
     */
    public void testDispatchWhenStageFails()
    {
        m_stage.m_fail = true;
        MleShutdownCallback callback = new MleShutdownCallback();
        assertFalse(callback.dispatch(new MleEvent(this, 1), null));
        assertEquals(1, m_stage.m_disposed);
        assertFalse(MleEventManager.okToExit());
    }
}
