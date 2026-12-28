/*
 * InterfaceTest.java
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

// Import standard Java packages.
import java.awt.Image;
import java.lang.reflect.Method;
import java.lang.reflect.Modifier;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.IMleObject;
import com.wizzer.mle.runtime.core.MleRole;
import com.wizzer.mle.runtime.core.MleRuntimeException;
import com.wizzer.mle.runtime.core.MleSet;
import com.wizzer.mle.runtime.core.MleSize;
import com.wizzer.mle.runtime.scheduler.MleTask;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.MleRenderEngine;
import com.wizzer.mle.parts.j2d.actors.IImageActor;
import com.wizzer.mle.parts.j2d.mrefs.IImageMediaRef;
import com.wizzer.mle.parts.j2d.props.IImageProperty;
import com.wizzer.mle.parts.j2d.props.IMlePropPart;
import com.wizzer.mle.parts.j2d.roles.I2dRole;
import com.wizzer.mle.parts.j2d.sets.I2dSet;
import com.wizzer.mle.parts.j2d.stages.I2dStage;

/**
 * This class is a unit test for the interfaces in the
 * <code>com.wizzer.mle.parts.j2d</code> packages.
 * <p>
 * The interfaces have no code. The tests check the methods that each interface
 * requires, because the other parts libraries are written against them, and
 * that an implementation can be used through its interface.
 * </p>
 */
public class InterfaceTest extends TestCase
{
    // Assert that the interface has the method, and that it returns the type.
    private void assertMethod(Class<?> type, String name, Class<?> returns, Class<?>... parameters)
    {
        try
        {
            Method m = type.getMethod(name, parameters);
            assertEquals(type.getSimpleName() + "." + name, returns, m.getReturnType());
        } catch (NoSuchMethodException ex)
        {
            fail(type.getSimpleName() + " has no method " + name);
        }
    }

    // Count the methods that an interface declares itself.
    private int declared(Class<?> type)
    {
        return type.getDeclaredMethods().length;
    }

    /**
     * Test that the types are interfaces.
     */
    public void testAreInterfaces()
    {
        assertTrue(IImageActor.class.isInterface());
        assertTrue(IImageMediaRef.class.isInterface());
        assertTrue(IMlePropPart.class.isInterface());
        assertTrue(IImageProperty.class.isInterface());
        assertTrue(I2dRole.class.isInterface());
        assertTrue(I2dSet.class.isInterface());
        assertTrue(I2dStage.class.isInterface());
    }

    /**
     * Test the methods of IImageActor.
     */
    public void testImageActorMethods()
    {
        assertMethod(IImageActor.class, "getWidth", int.class);
        assertMethod(IImageActor.class, "getHeight", int.class);
        assertEquals(2, declared(IImageActor.class));
    }

    /**
     * Test the methods of IImageMediaRef. Reading can fail with a runtime
     * exception.
     */
    public void testImageMediaRefMethods() throws NoSuchMethodException
    {
        assertMethod(IImageMediaRef.class, "read", Image.class);
        Class<?>[] exceptions = IImageMediaRef.class.getMethod("read").getExceptionTypes();
        assertEquals(1, exceptions.length);
        assertEquals(MleRuntimeException.class, exceptions[0]);
        assertEquals(1, declared(IImageMediaRef.class));
    }

    /**
     * Test the methods of IMlePropPart.
     */
    public void testPropPartMethods() throws NoSuchMethodException
    {
        assertMethod(IMlePropPart.class, "push", boolean.class, IMleObject.class);
        assertMethod(IMlePropPart.class, "pull", boolean.class, IMleObject.class);
        assertMethod(IMlePropPart.class, "equals", boolean.class, IMlePropPart.class);
        assertMethod(IMlePropPart.class, "toString", String.class);
        assertEquals(MleRuntimeException.class,
            IMlePropPart.class.getMethod("push", IMleObject.class).getExceptionTypes()[0]);
        assertEquals(MleRuntimeException.class,
            IMlePropPart.class.getMethod("pull", IMleObject.class).getExceptionTypes()[0]);
    }

    /**
     * Test that an image property is a property part, and has the methods
     * that get the size of an image.
     */
    public void testImagePropertyMethods()
    {
        assertTrue(IMlePropPart.class.isAssignableFrom(IImageProperty.class));
        assertMethod(IImageProperty.class, "getWidth", int.class, IMleObject.class);
        assertMethod(IImageProperty.class, "getHeight", int.class, IMleObject.class);
        assertEquals(2, declared(IImageProperty.class));
    }

    /**
     * Test the methods of I2dRole.
     */
    public void testRoleMethods()
    {
        assertMethod(I2dRole.class, "getBounds", void.class, float[].class, float[].class);
        assertMethod(I2dRole.class, "setBounds", void.class, float[].class, float[].class);
        assertEquals(2, declared(I2dRole.class));
    }

    /**
     * Test the methods of I2dSet.
     */
    public void testSetMethods()
    {
        assertMethod(I2dSet.class, "attachRoles", void.class, MleRole.class, MleRole.class);
        assertMethod(I2dSet.class, "detach", void.class, MleRole.class);
        assertEquals(2, declared(I2dSet.class));
    }

    /**
     * Test the methods of I2dStage.
     */
    public void testStageMethods()
    {
        assertMethod(I2dStage.class, "addSet", MleTask.class, MleRenderEngine.class, MleSet.class);
        assertMethod(I2dStage.class, "getSize", MleSize.class);
        assertEquals(2, declared(I2dStage.class));
    }

    /**
     * Test that the interfaces are public, and have no fields or
     * constructors of their own.
     */
    public void testInterfacesArePublic()
    {
        Class<?>[] types = { IImageActor.class, IImageMediaRef.class, IMlePropPart.class,
            IImageProperty.class, I2dRole.class, I2dSet.class, I2dStage.class };
        for (Class<?> type : types)
        {
            assertTrue(type.getSimpleName(), Modifier.isPublic(type.getModifiers()));
            assertEquals(type.getSimpleName(), 0, type.getDeclaredFields().length);
        }
    }

    /**
     * Test using an image actor through its interface.
     */
    public void testImageActorImplementation()
    {
        IImageActor actor = new IImageActor()
        {
            public int getWidth() { return 32; }
            public int getHeight() { return 16; }
        };
        assertEquals(32, actor.getWidth());
        assertEquals(16, actor.getHeight());
    }

    /**
     * Test using a role through its interface. The bounds are copied into the
     * arrays of the caller.
     */
    public void testRoleImplementation()
    {
        I2dRole role = new I2dRole()
        {
            private float[] m_min = { 0.0f, 0.0f };
            private float[] m_max = { 0.0f, 0.0f };

            public void getBounds(float[] min, float[] max)
            {
                System.arraycopy(m_min, 0, min, 0, 2);
                System.arraycopy(m_max, 0, max, 0, 2);
            }

            public void setBounds(float[] min, float[] max)
            {
                m_min = min.clone();
                m_max = max.clone();
            }
        };
        role.setBounds(new float[] { 1.0f, 2.0f }, new float[] { 3.0f, 4.0f });
        float[] min = new float[2];
        float[] max = new float[2];
        role.getBounds(min, max);
        assertEquals(1.0f, min[0], 0.0f);
        assertEquals(2.0f, min[1], 0.0f);
        assertEquals(3.0f, max[0], 0.0f);
        assertEquals(4.0f, max[1], 0.0f);
    }

    /**
     * Test using an image property through both of its interfaces.
     */
    public void testImagePropertyImplementation() throws MleRuntimeException
    {
        IImageProperty property = new IImageProperty()
        {
            public boolean push(IMleObject obj) { return obj != null; }
            public boolean pull(IMleObject obj) { return obj != null; }
            public boolean equals(IMlePropPart other) { return other == this; }
            public int getWidth(IMleObject obj) { return 5; }
            public int getHeight(IMleObject obj) { return 6; }
        };
        IMlePropPart part = property;
        assertFalse(part.push(null));
        assertFalse(part.pull(null));
        assertTrue(part.equals((IMlePropPart)property));
        assertEquals(5, property.getWidth(null));
        assertEquals(6, property.getHeight(null));
    }

    /**
     * Test using an image media reference through its interface.
     */
    public void testImageMediaRefImplementation() throws MleRuntimeException
    {
        final Image image = new java.awt.image.BufferedImage(1, 1, java.awt.image.BufferedImage.TYPE_INT_RGB);
        IImageMediaRef ref = new IImageMediaRef()
        {
            public Image read() throws MleRuntimeException { return image; }
        };
        assertSame(image, ref.read());
    }

    /**
     * Test using a set through its interface.
     */
    public void testSetImplementation() throws MleRuntimeException
    {
        final int[] calls = new int[2];
        I2dSet set = new I2dSet()
        {
            public void attachRoles(MleRole curR, MleRole newR) { calls[0]++; }
            public void detach(MleRole curR) { calls[1]++; }
        };
        set.attachRoles(null, null);
        set.detach(null);
        set.detach(null);
        assertEquals(1, calls[0]);
        assertEquals(2, calls[1]);
    }
}
