/*
 * MleBoundsTest.java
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
import com.wizzer.mle.parts.MleBounds;

/**
 * This class is a unit test for com.wizzer.mle.parts.MleBounds.
 */
public class MleBoundsTest extends TestCase
{
    /**
     * Test the integer limits.
     */
    public void testLimits()
    {
        assertEquals(Integer.MIN_VALUE, MleBounds.INT_MIN);
        assertEquals(Integer.MAX_VALUE, MleBounds.INT_MAX);
    }

    /**
     * Test the default constructor. All of the boundaries are zero.
     */
    public void testDefaultConstructor()
    {
        MleBounds bounds = new MleBounds();
        assertEquals(0, bounds.m_min_x);
        assertEquals(0, bounds.m_min_y);
        assertEquals(0, bounds.m_max_x);
        assertEquals(0, bounds.m_max_y);
    }

    /**
     * Test setting the boundaries.
     */
    public void testSetBoundaries()
    {
        MleBounds bounds = new MleBounds();
        bounds.m_min_x = -10;
        bounds.m_min_y = -20;
        bounds.m_max_x = 30;
        bounds.m_max_y = 40;
        assertEquals(-10, bounds.m_min_x);
        assertEquals(-20, bounds.m_min_y);
        assertEquals(30, bounds.m_max_x);
        assertEquals(40, bounds.m_max_y);
    }

    /**
     * Test the copy constructor.
     */
    public void testCopyConstructor()
    {
        MleBounds bounds = new MleBounds();
        bounds.m_min_x = 1;
        bounds.m_min_y = 2;
        bounds.m_max_x = 3;
        bounds.m_max_y = 4;
        MleBounds copy = new MleBounds(bounds);
        assertNotSame(bounds, copy);
        assertEquals(1, copy.m_min_x);
        assertEquals(2, copy.m_min_y);
        assertEquals(3, copy.m_max_x);
        assertEquals(4, copy.m_max_y);
    }

    /**
     * Test that a copy is independent of the original.
     */
    public void testCopyIsIndependent()
    {
        MleBounds bounds = new MleBounds();
        bounds.m_max_x = 5;
        MleBounds copy = new MleBounds(bounds);
        bounds.m_max_x = 99;
        copy.m_min_y = -7;
        assertEquals(5, copy.m_max_x);
        assertEquals(0, bounds.m_min_y);
    }

    /**
     * Test that the limits can be used to start a search for the bounds of
     * a set of points: the first point replaces both limits.
     */
    public void testLimitsAsInitialBounds()
    {
        MleBounds bounds = new MleBounds();
        bounds.m_min_x = MleBounds.INT_MAX;
        bounds.m_min_y = MleBounds.INT_MAX;
        bounds.m_max_x = MleBounds.INT_MIN;
        bounds.m_max_y = MleBounds.INT_MIN;
        int[][] points = { { 3, -4 }, { -2, 8 }, { 10, 1 } };
        for (int[] p : points)
        {
            bounds.m_min_x = Math.min(bounds.m_min_x, p[0]);
            bounds.m_max_x = Math.max(bounds.m_max_x, p[0]);
            bounds.m_min_y = Math.min(bounds.m_min_y, p[1]);
            bounds.m_max_y = Math.max(bounds.m_max_y, p[1]);
        }
        assertEquals(-2, bounds.m_min_x);
        assertEquals(10, bounds.m_max_x);
        assertEquals(-4, bounds.m_min_y);
        assertEquals(8, bounds.m_max_y);
    }
}
