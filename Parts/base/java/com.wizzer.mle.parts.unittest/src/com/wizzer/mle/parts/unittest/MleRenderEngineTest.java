/*
 * MleRenderEngineTest.java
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

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.MleRenderEngine;

/**
 * This class is a unit test for com.wizzer.mle.parts.j2d.MleRenderEngine.
 * <p>
 * The render engine is abstract, so the tests use a renderer that records
 * what it was given when it runs.
 * </p>
 */
public class MleRenderEngineTest extends TestCase
{
    // A renderer that records its call data and client data when it runs.
    private static class TestRenderer extends MleRenderEngine
    {
        volatile Object m_seenCallData = null;
        volatile Object m_seenClientData = null;
        volatile boolean m_ran = false;

        TestRenderer()
        {
            super();
        }

        TestRenderer(String name)
        {
            super(name);
        }

        public void run()
        {
            m_seenCallData = getCallData();
            m_seenClientData = getClientData();
            m_ran = true;
        }
    }

    /**
     * Test that a render engine is a thread.
     */
    public void testIsAThread()
    {
        assertTrue(new TestRenderer() instanceof Thread);
    }

    /**
     * Test the default constructor. There is no call data or client data.
     */
    public void testDefaultConstructor()
    {
        TestRenderer renderer = new TestRenderer();
        assertNull(renderer.getCallData());
        assertNull(renderer.getClientData());
    }

    /**
     * Test the constructor that names the thread.
     */
    public void testNamedConstructor()
    {
        TestRenderer renderer = new TestRenderer("renderer-one");
        assertEquals("renderer-one", renderer.getName());
        assertNull(renderer.getCallData());
        assertNull(renderer.getClientData());
    }

    /**
     * Test setting and getting the call data.
     */
    public void testCallData()
    {
        TestRenderer renderer = new TestRenderer();
        Object data = new Object();
        renderer.setCallData(data);
        assertSame(data, renderer.getCallData());
        renderer.setCallData(null);
        assertNull(renderer.getCallData());
    }

    /**
     * Test setting and getting the client data.
     */
    public void testClientData()
    {
        TestRenderer renderer = new TestRenderer();
        Object data = "client";
        renderer.setClientData(data);
        assertSame(data, renderer.getClientData());
        renderer.setClientData(null);
        assertNull(renderer.getClientData());
    }

    /**
     * Test that the call data and the client data are separate.
     */
    public void testDataIsSeparate()
    {
        TestRenderer renderer = new TestRenderer();
        renderer.setCallData("call");
        assertNull(renderer.getClientData());
        renderer.setClientData("client");
        assertEquals("call", renderer.getCallData());
        assertEquals("client", renderer.getClientData());
    }

    /**
     * Test that a renderer can read its data when it runs as a thread.
     */
    public void testRunsWithItsData() throws InterruptedException
    {
        TestRenderer renderer = new TestRenderer();
        Object call = new Object();
        Object client = new Object();
        renderer.setCallData(call);
        renderer.setClientData(client);
        renderer.start();
        renderer.join(5000);
        assertTrue(renderer.m_ran);
        assertSame(call, renderer.m_seenCallData);
        assertSame(client, renderer.m_seenClientData);
    }
}
