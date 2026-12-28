/*
 * MleJ2dPlatformDataTest.java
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
import com.wizzer.mle.parts.j2d.MleJ2dPlatformData;

/**
 * This class is a unit test for com.wizzer.mle.parts.j2d.MleJ2dPlatformData.
 */
public class MleJ2dPlatformDataTest extends TestCase
{
    /**
     * Test the default constructor.
     */
    public void testDefaultConstructor()
    {
        MleJ2dPlatformData data = new MleJ2dPlatformData();
        assertEquals(0, data.m_width);
        assertEquals(0, data.m_height);
    }

    /**
     * Test setting the size of the display.
     */
    public void testSetSize()
    {
        MleJ2dPlatformData data = new MleJ2dPlatformData();
        data.m_width = 640;
        data.m_height = 480;
        assertEquals(640, data.m_width);
        assertEquals(480, data.m_height);
    }

    /**
     * Test that each instance has its own values.
     */
    public void testInstancesAreIndependent()
    {
        MleJ2dPlatformData a = new MleJ2dPlatformData();
        MleJ2dPlatformData b = new MleJ2dPlatformData();
        a.m_width = 100;
        assertEquals(0, b.m_width);
    }
}
