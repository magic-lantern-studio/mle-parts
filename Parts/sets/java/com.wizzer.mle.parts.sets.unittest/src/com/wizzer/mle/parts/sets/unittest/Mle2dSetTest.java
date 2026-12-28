/*
 * Mle2dSetTest.java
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
package com.wizzer.mle.parts.sets.unittest;

// Import standard Java packages.
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;

// Import JUnit classes.
import org.junit.After;
import org.junit.Assert;
import org.junit.Assume;
import org.junit.Before;
import org.junit.Test;

// Import Magic Lantern Math classes.
import com.wizzer.mle.math.MlVector2;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.IMleProp;
import com.wizzer.mle.runtime.core.MleRole;
import com.wizzer.mle.runtime.core.MleRuntimeException;
import com.wizzer.mle.runtime.core.MleSet;
import com.wizzer.mle.runtime.event.IMlePropChangeListener;
import com.wizzer.mle.runtime.event.MlePropChangeEvent;
import com.wizzer.mle.runtime.scheduler.MleTask;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.MleBufferedImage;
import com.wizzer.mle.parts.j2d.sets.I2dSet;
import com.wizzer.mle.parts.roles.Mle2dRole;
import com.wizzer.mle.parts.sets.Mle2dSet;

/**
 * This class is a unit test for com.wizzer.mle.parts.sets.Mle2dSet.
 * <p>
 * A 2D set adds itself to the 2D stage when it is made, so the tests set up a
 * title and a stage with {@link MleSetFixture}. The stage owns a window. The
 * window is not shown, but it can only be made when the computer has a display,
 * so the tests are skipped when there is none. They use JUnit 4 for this: a
 * JUnit 3 test can not be skipped.
 * </p>
 */
public class Mle2dSetTest
{
    // A set that gives the tests access to the protected members.
    private static class TestSet extends Mle2dSet
    {
        MleBufferedImage imageBuffer() { return m_imageBuffer; }
        MleTask renderTask() { return m_renderCBId; }
        Object resizeCallbackId() { return m_resizeCBId; }
        Mle2dRole headRole() { return m_headRole; }
    }

    // A role that does nothing.
    private static class TestRole extends Mle2dRole
    {
        public void draw(MleBufferedImage buffer) {}
    }

    // A property that has two floats as its value.
    private static IMleProp floats(float x, float y) throws IOException
    {
        ByteArrayOutputStream bytes = new ByteArrayOutputStream();
        DataOutputStream out = new DataOutputStream(bytes);
        out.writeFloat(x);
        out.writeFloat(y);
        final byte[] data = bytes.toByteArray();
        return new IMleProp()
        {
            public int getType() { return IMleProp.PROP_TYPE_UNKNOWN; }
            public int getLength() { return data.length; }
            public ByteArrayInputStream getStream() { return new ByteArrayInputStream(data); }
        };
    }

    private MleSetFixture m_fixture;

    @Before
    public void setUp() throws Exception
    {
        Assume.assumeTrue("needs a display", MleSetFixture.hasDisplay());
        m_fixture = new MleSetFixture();
        m_fixture.setUp();
    }

    @After
    public void tearDown()
    {
        MleSet.setCurrentSet(null);
        if (m_fixture != null)
            m_fixture.tearDown();
    }

    @Test
    public void types()
    {
        TestSet set = new TestSet();
        Assert.assertTrue(set instanceof MleSet);
        Assert.assertTrue(set instanceof I2dSet);
    }

    @Test
    public void constructorSetsTheDefaultProperties()
    {
        TestSet set = new TestSet();
        Assert.assertEquals(0.0f, set.position.m_vector[0], 0.0f);
        Assert.assertEquals(0.0f, set.position.m_vector[1], 0.0f);
        Assert.assertEquals(640.0f, set.size.m_vector[0], 0.0f);
        Assert.assertEquals(480.0f, set.size.m_vector[1], 0.0f);
    }

    @Test
    public void constructorSchedulesTheRenderer()
    {
        Assert.assertEquals(0, m_fixture.m_setPhase.getNumberOfTasks());
        TestSet set = new TestSet();
        Assert.assertEquals(1, m_fixture.m_setPhase.getNumberOfTasks());
        Assert.assertNotNull(set.renderTask());
        Assert.assertSame(set.renderTask(), m_fixture.m_setPhase.getTask(0));
    }

    @Test
    public void eachSetSchedulesItsOwnRenderer()
    {
        TestSet a = new TestSet();
        TestSet b = new TestSet();
        Assert.assertEquals(2, m_fixture.m_setPhase.getNumberOfTasks());
        Assert.assertNotSame(a.renderTask(), b.renderTask());
    }

    @Test
    public void constructorMakesTheImageBuffer()
    {
        TestSet set = new TestSet();
        MleBufferedImage buffer = set.imageBuffer();
        Assert.assertNotNull(buffer);
        Assert.assertEquals(MleSetFixture.WIDTH, buffer.getWidth());
        Assert.assertEquals(MleSetFixture.HEIGHT, buffer.getHeight());
    }

    @Test
    public void imageBufferSharesThePixelsOfTheStage()
    {
        TestSet set = new TestSet();
        MleBufferedImage stageBuffer = m_fixture.m_stage.getPixelBuffer();
        Assert.assertNotSame(stageBuffer, set.imageBuffer());
        Assert.assertSame(stageBuffer.getRaster(), set.imageBuffer().getRaster());
        // A pixel that is set on the stage can be read from the set.
        stageBuffer.setRGB(3, 4, 0xFF123456);
        Assert.assertEquals(0xFF123456, set.imageBuffer().getRGB(3, 4));
    }

    @Test
    public void getProperty() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        Assert.assertSame(set.position, set.getProperty("position"));
        Assert.assertSame(set.size, set.getProperty("size"));
    }

    @Test(expected = MleRuntimeException.class)
    public void getUnknownProperty() throws MleRuntimeException
    {
        new TestSet().getProperty("color");
    }

    @Test(expected = MleRuntimeException.class)
    public void getPropertyWithNullName() throws MleRuntimeException
    {
        new TestSet().getProperty(null);
    }

    @Test
    public void setPositionProperty() throws Exception
    {
        TestSet set = new TestSet();
        set.setProperty("position", floats(12.5f, -7.0f));
        Assert.assertEquals(12.5f, set.position.m_vector[0], 0.0f);
        Assert.assertEquals(-7.0f, set.position.m_vector[1], 0.0f);
        // The size is not changed.
        Assert.assertEquals(640.0f, set.size.m_vector[0], 0.0f);
    }

    @Test
    public void setSizeProperty() throws Exception
    {
        TestSet set = new TestSet();
        set.setProperty("size", floats(320.0f, 200.0f));
        Assert.assertEquals(320.0f, set.size.m_vector[0], 0.0f);
        Assert.assertEquals(200.0f, set.size.m_vector[1], 0.0f);
        Assert.assertEquals(0.0f, set.position.m_vector[0], 0.0f);
    }

    @Test
    public void setPropertyNotifiesTheListeners() throws Exception
    {
        TestSet set = new TestSet();
        final List<MlePropChangeEvent> events = new ArrayList<MlePropChangeEvent>();
        set.addPropertyChangeListener("position", new IMlePropChangeListener()
        {
            public void propChangedEvent(MlePropChangeEvent event) { events.add(event); }
        });
        set.setProperty("position", floats(5.0f, 6.0f));
        Assert.assertEquals(1, events.size());
        MlePropChangeEvent event = events.get(0);
        Assert.assertEquals("position", event.getPropertyName());
        MlVector2 oldValue = (MlVector2)event.getOldValue();
        MlVector2 newValue = (MlVector2)event.getNewValue();
        Assert.assertEquals(0.0f, oldValue.m_vector[0], 0.0f);
        Assert.assertEquals(5.0f, newValue.m_vector[0], 0.0f);
        Assert.assertEquals(6.0f, newValue.m_vector[1], 0.0f);
    }

    @Test
    public void listenerOfOneProperty() throws Exception
    {
        TestSet set = new TestSet();
        final int[] calls = new int[1];
        set.addPropertyChangeListener("size", new IMlePropChangeListener()
        {
            public void propChangedEvent(MlePropChangeEvent event) { calls[0]++; }
        });
        set.setProperty("position", floats(1.0f, 1.0f));
        Assert.assertEquals(0, calls[0]);
        set.setProperty("size", floats(1.0f, 1.0f));
        Assert.assertEquals(1, calls[0]);
    }

    @Test(expected = MleRuntimeException.class)
    public void setUnknownProperty() throws Exception
    {
        new TestSet().setProperty("color", floats(1.0f, 1.0f));
    }

    @Test(expected = MleRuntimeException.class)
    public void setPropertyWithNullName() throws Exception
    {
        new TestSet().setProperty(null, floats(1.0f, 1.0f));
    }

    @Test
    public void setPropertyWithTooLittleData() throws Exception
    {
        TestSet set = new TestSet();
        final byte[] data = { 0, 0, 0, 0 };
        IMleProp shortProperty = new IMleProp()
        {
            public int getType() { return IMleProp.PROP_TYPE_UNKNOWN; }
            public int getLength() { return data.length; }
            public ByteArrayInputStream getStream() { return new ByteArrayInputStream(data); }
        };
        try
        {
            set.setProperty("size", shortProperty);
            Assert.fail("expected MleRuntimeException");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
        Assert.assertEquals(640.0f, set.size.m_vector[0], 0.0f);
    }

    @Test(expected = MleRuntimeException.class)
    public void setPropertyArray() throws MleRuntimeException
    {
        new TestSet().setPropertyArray("size", 8, 2, new ByteArrayInputStream(new byte[8]));
    }

    @Test
    public void attachFirstRole() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        TestRole a = new TestRole();
        set.attachRoles(null, a);
        Assert.assertSame(a, set.headRole());
        Assert.assertNull(a.m_prev);
        Assert.assertNull(a.m_next);
    }

    @Test
    public void attachRolesToTheEnd() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        TestRole a = new TestRole();
        TestRole b = new TestRole();
        TestRole c = new TestRole();
        set.attachRoles(null, a);
        set.attachRoles(null, b);
        set.attachRoles(null, c);
        Assert.assertSame(a, set.headRole());
        Assert.assertSame(b, a.m_next);
        Assert.assertSame(c, b.m_next);
        Assert.assertNull(c.m_next);
        Assert.assertSame(b, c.m_prev);
        Assert.assertSame(a, b.m_prev);
        Assert.assertNull(a.m_prev);
    }

    @Test
    public void attachRoleAfterARole() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        TestRole a = new TestRole();
        TestRole c = new TestRole();
        TestRole b = new TestRole();
        set.attachRoles(null, a);
        set.attachRoles(null, c);
        // Put b between a and c.
        set.attachRoles(a, b);
        Assert.assertSame(b, a.m_next);
        Assert.assertSame(c, b.m_next);
        Assert.assertSame(a, b.m_prev);
        Assert.assertSame(b, c.m_prev);
        Assert.assertSame(a, set.headRole());
    }

    @Test
    public void attachRoleAfterTheLastRole() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        TestRole a = new TestRole();
        TestRole b = new TestRole();
        set.attachRoles(null, a);
        set.attachRoles(a, b);
        Assert.assertSame(b, a.m_next);
        Assert.assertSame(a, b.m_prev);
        Assert.assertNull(b.m_next);
    }

    @Test(expected = MleRuntimeException.class)
    public void attachNullRole() throws MleRuntimeException
    {
        new TestSet().attachRoles(null, null);
    }

    // Make a set that has the roles a, b and c in that order.
    private TestSet setWithThreeRoles(TestRole a, TestRole b, TestRole c) throws MleRuntimeException
    {
        TestSet set = new TestSet();
        set.attachRoles(null, a);
        set.attachRoles(null, b);
        set.attachRoles(null, c);
        return set;
    }

    @Test
    public void detachTheFirstRole() throws MleRuntimeException
    {
        TestRole a = new TestRole(), b = new TestRole(), c = new TestRole();
        TestSet set = setWithThreeRoles(a, b, c);
        set.detach(a);
        Assert.assertSame(b, set.headRole());
        Assert.assertNull(b.m_prev);
        Assert.assertSame(c, b.m_next);
    }

    @Test
    public void detachAMiddleRole() throws MleRuntimeException
    {
        TestRole a = new TestRole(), b = new TestRole(), c = new TestRole();
        TestSet set = setWithThreeRoles(a, b, c);
        set.detach(b);
        Assert.assertSame(a, set.headRole());
        Assert.assertSame(c, a.m_next);
        Assert.assertSame(a, c.m_prev);
    }

    @Test
    public void detachTheLastRole() throws MleRuntimeException
    {
        TestRole a = new TestRole(), b = new TestRole(), c = new TestRole();
        TestSet set = setWithThreeRoles(a, b, c);
        set.detach(c);
        Assert.assertSame(b, a.m_next);
        Assert.assertNull(b.m_next);
    }

    @Test
    public void detachTheOnlyRole() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        TestRole a = new TestRole();
        set.attachRoles(null, a);
        set.detach(a);
        Assert.assertNull(set.headRole());
    }

    @Test(expected = MleRuntimeException.class)
    public void detachNullRole() throws MleRuntimeException
    {
        new TestSet().detach(null);
    }

    @Test
    public void initInstallsTheResizeCallback() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        Assert.assertNull(set.resizeCallbackId());
        set.init();
        Assert.assertNotNull(set.resizeCallbackId());
    }

    @Test
    public void disposeUnschedulesTheRenderer() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        set.init();
        Assert.assertEquals(1, m_fixture.m_setPhase.getNumberOfTasks());
        set.dispose();
        Assert.assertEquals(0, m_fixture.m_setPhase.getNumberOfTasks());
    }

    @Test
    public void disposeWithoutInit() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        set.dispose();
        Assert.assertEquals(0, m_fixture.m_setPhase.getNumberOfTasks());
    }

    @Test
    public void disposeDisposesOfTheRoles() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        // A role is placed in the set that is current when it is made.
        MleSet.setCurrentSet(set);
        TestRole a = new TestRole();
        TestRole b = new TestRole();
        set.attachRoles(null, a);
        set.attachRoles(null, b);
        set.dispose();
        Assert.assertNull(set.headRole());
    }

    @Test
    public void handleResizeEventMakesANewImageBuffer() throws MleRuntimeException
    {
        TestSet set = new TestSet();
        MleBufferedImage old = set.imageBuffer();
        m_fixture.m_stage.resize(0, 0, 60, 40);
        Assert.assertTrue(set.handleResizeEvent(m_fixture.m_stage));
        MleBufferedImage buffer = set.imageBuffer();
        Assert.assertNotSame(old, buffer);
        Assert.assertEquals(60, buffer.getWidth());
        Assert.assertEquals(40, buffer.getHeight());
        Assert.assertSame(m_fixture.m_stage.getPixelBuffer().getRaster(), buffer.getRaster());
    }
}
