/*
 * Mle2dRoleTest.java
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
package com.wizzer.mle.parts.roles.unittest;

// Import standard Java packages.
import java.io.ByteArrayInputStream;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.IMleProp;
import com.wizzer.mle.runtime.core.MleActor;
import com.wizzer.mle.runtime.core.MleRole;
import com.wizzer.mle.runtime.core.MleRuntimeException;
import com.wizzer.mle.runtime.core.MleSet;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.MleBufferedImage;
import com.wizzer.mle.parts.j2d.roles.I2dRole;
import com.wizzer.mle.parts.j2d.sets.I2dSet;
import com.wizzer.mle.parts.roles.Mle2dRole;

/**
 * This class is a unit test for com.wizzer.mle.parts.roles.Mle2dRole.
 * <p>
 * The role is abstract, so the tests use a role that records the calls to
 * <code>draw</code>. They also use a set that records the roles that were
 * detached from it.
 * </p>
 */
public class Mle2dRoleTest extends TestCase
{
    // A role that records that it was drawn.
    private static class TestRole extends Mle2dRole
    {
        int m_drawn = 0;
        TestRole() { super(); }
        TestRole(MleActor actor) { super(actor); }
        public void draw(MleBufferedImage buffer) { m_drawn++; }
        MleSet getSet() { return m_set; }
    }

    // A set that records the roles that were detached.
    private static class TestSet extends MleSet implements I2dSet
    {
        int m_detached = 0;
        MleRole m_lastDetached = null;
        boolean m_fail = false;

        public void attachRoles(MleRole curR, MleRole newR) throws MleRuntimeException {}
        public void detach(MleRole curR) throws MleRuntimeException
        {
            m_detached++;
            m_lastDetached = curR;
            if (m_fail)
                throw new MleRuntimeException("can not detach");
        }
        public void init() throws MleRuntimeException {}
        public void dispose() throws MleRuntimeException {}
        public Object getProperty(String name) throws MleRuntimeException { return null; }
        public void setProperty(String name, IMleProp property) throws MleRuntimeException {}
        public void setPropertyArray(String name, int length, int nElements, ByteArrayInputStream value)
            throws MleRuntimeException {}
    }

    protected void tearDown()
    {
        // Leave no current set for other tests.
        MleSet.setCurrentSet(null);
    }

    /**
     * Test that a 2D role is a role and implements the 2D role interface.
     */
    public void testTypes()
    {
        TestRole role = new TestRole();
        assertTrue(role instanceof MleRole);
        assertTrue(role instanceof I2dRole);
    }

    /**
     * Test the default constructor. The links to the other roles are empty.
     */
    public void testDefaultConstructor()
    {
        TestRole role = new TestRole();
        assertNull(role.m_prev);
        assertNull(role.m_next);
        assertNull(role.getActor());
    }

    /**
     * Test the constructor that takes an actor. The role is attached to the
     * actor.
     */
    public void testActorConstructor()
    {
        MleRoleActorFixture.Actor actor = new MleRoleActorFixture.Actor();
        TestRole role = new TestRole(actor);
        assertSame(actor, role.getActor());
        assertSame(role, actor.getRole());
    }

    /**
     * Test the default bounds. They cover a screen of 640 by 480 pixels.
     */
    public void testDefaultBounds()
    {
        float[] min = new float[2];
        float[] max = new float[2];
        new TestRole().getBounds(min, max);
        assertEquals(0.0f, min[0], 0.0f);
        assertEquals(0.0f, min[1], 0.0f);
        assertEquals(639.0f, max[0], 0.0f);
        assertEquals(479.0f, max[1], 0.0f);
    }

    /**
     * Test that the actor constructor sets the same default bounds.
     */
    public void testDefaultBoundsWithActor()
    {
        float[] min = new float[2];
        float[] max = new float[2];
        new TestRole(new MleRoleActorFixture.Actor()).getBounds(min, max);
        assertEquals(0.0f, min[0], 0.0f);
        assertEquals(639.0f, max[0], 0.0f);
        assertEquals(479.0f, max[1], 0.0f);
    }

    /**
     * Test setting and getting the bounds.
     */
    public void testSetAndGetBounds()
    {
        TestRole role = new TestRole();
        role.setBounds(new float[] { 10.0f, 20.0f }, new float[] { 110.0f, 220.0f });
        float[] min = new float[2];
        float[] max = new float[2];
        role.getBounds(min, max);
        assertEquals(10.0f, min[0], 0.0f);
        assertEquals(20.0f, min[1], 0.0f);
        assertEquals(110.0f, max[0], 0.0f);
        assertEquals(220.0f, max[1], 0.0f);
    }

    /**
     * Test that the role copies the bounds. Changing the arrays that were
     * passed in or returned does not change the role.
     */
    public void testBoundsAreCopied()
    {
        TestRole role = new TestRole();
        float[] min = { 1.0f, 2.0f };
        float[] max = { 3.0f, 4.0f };
        role.setBounds(min, max);
        min[0] = 99.0f;
        max[1] = 99.0f;
        float[] gotMin = new float[2];
        float[] gotMax = new float[2];
        role.getBounds(gotMin, gotMax);
        assertEquals(1.0f, gotMin[0], 0.0f);
        assertEquals(4.0f, gotMax[1], 0.0f);
        gotMin[1] = -5.0f;
        float[] again = new float[2];
        role.getBounds(again, new float[2]);
        assertEquals(2.0f, again[1], 0.0f);
    }

    /**
     * Test that the bounds of each role are its own.
     */
    public void testBoundsAreForEachRole()
    {
        TestRole a = new TestRole();
        TestRole b = new TestRole();
        a.setBounds(new float[] { 5.0f, 5.0f }, new float[] { 6.0f, 6.0f });
        float[] min = new float[2];
        float[] max = new float[2];
        b.getBounds(min, max);
        assertEquals(0.0f, min[0], 0.0f);
        assertEquals(639.0f, max[0], 0.0f);
    }

    /**
     * Test that a role is placed in the current set when it is made.
     */
    public void testRoleTakesTheCurrentSet()
    {
        TestSet set = new TestSet();
        MleSet.setCurrentSet(set);
        assertSame(set, new TestRole().getSet());
        assertSame(set, new TestRole(new MleRoleActorFixture.Actor()).getSet());
    }

    /**
     * Test that a role made when there is no current set has no set.
     */
    public void testRoleWithoutSet()
    {
        MleSet.setCurrentSet(null);
        assertNull(new TestRole().getSet());
    }

    /**
     * Test the links to the previous and the next role.
     */
    public void testLinks()
    {
        TestRole a = new TestRole();
        TestRole b = new TestRole();
        a.m_next = b;
        b.m_prev = a;
        assertSame(b, a.m_next);
        assertSame(a, b.m_prev);
    }

    /**
     * Test drawing through the abstract method.
     */
    public void testDraw()
    {
        TestRole role = new TestRole();
        role.draw(new MleBufferedImage(2, 2, MleBufferedImage.TYPE_INT_ARGB));
        assertEquals(1, role.m_drawn);
    }

    /**
     * Test disposing of a role. The role is detached from its set.
     */
    public void testDispose()
    {
        TestSet set = new TestSet();
        MleSet.setCurrentSet(set);
        TestRole role = new TestRole();
        role.dispose();
        assertEquals(1, set.m_detached);
        assertSame(role, set.m_lastDetached);
    }

    /**
     * Test disposing of a role when the set fails to detach it. The failure
     * is not passed on.
     */
    public void testDisposeWhenDetachFails()
    {
        TestSet set = new TestSet();
        set.m_fail = true;
        MleSet.setCurrentSet(set);
        TestRole role = new TestRole();
        role.dispose();
        assertEquals(1, set.m_detached);
    }

    /**
     * Test disposing of a role that is not in a set. There is nothing to
     * detach it from, and nothing is thrown.
     */
    public void testDisposeWithoutSet()
    {
        MleSet.setCurrentSet(null);
        new TestRole().dispose();
    }
}
