/*
 * MleImagePropertyTest.java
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
package com.wizzer.mle.parts.props.unittest;

// Import standard Java packages.
import java.awt.image.BufferedImage;
import java.io.ByteArrayInputStream;
import java.io.File;
import java.io.IOException;
import java.nio.file.Files;
import javax.imageio.ImageIO;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.IMleObject;
import com.wizzer.mle.runtime.core.IMleProp;
import com.wizzer.mle.runtime.core.MleActor;
import com.wizzer.mle.runtime.core.MleRuntimeException;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.props.IImageProperty;
import com.wizzer.mle.parts.j2d.props.IMlePropPart;
import com.wizzer.mle.parts.mrefs.MleImageMediaRef;
import com.wizzer.mle.parts.props.MleImageProperty;
import com.wizzer.mle.parts.roles.MleImageRole;

/**
 * This class is a unit test for com.wizzer.mle.parts.props.MleImageProperty.
 * <p>
 * The property moves an image from a media reference to the role of an actor.
 * The tests use an actor that has an image role, and a media reference that
 * has the name of an image file that the tests write to a temporary directory.
 * They do not need a display.
 * </p>
 */
public class MleImagePropertyTest extends TestCase
{
    // An actor that does nothing.
    private static class TestActor extends MleActor
    {
        public void init() throws MleRuntimeException {}
        public void dispose() throws MleRuntimeException {}
        public Object getProperty(String name) throws MleRuntimeException { return null; }
        public void setProperty(String name, IMleProp property) throws MleRuntimeException {}
        public void setPropertyArray(String name, int length, int nElements, ByteArrayInputStream value)
            throws MleRuntimeException {}
    }

    private File m_dir;

    protected void setUp() throws IOException
    {
        m_dir = Files.createTempDirectory("mleprops").toFile();
    }

    protected void tearDown()
    {
        File[] files = m_dir.listFiles();
        if (files != null)
            for (File f : files)
                f.delete();
        m_dir.delete();
    }

    // Make a media reference for an image file of the given size.
    private MleImageMediaRef makeReference(String name, int width, int height) throws IOException
    {
        BufferedImage image = new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
        File file = new File(m_dir, name);
        assertTrue(ImageIO.write(image, "png", file));
        return makeReferenceTo(file);
    }

    // Make a media reference for a file name.
    private MleImageMediaRef makeReferenceTo(File file)
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        byte[] media = file.getPath().getBytes();
        ref.registerMedia(0, media.length, media);
        return ref;
    }

    // Make an actor that has an image role.
    private TestActor makeActor()
    {
        TestActor actor = new TestActor();
        actor.attachRole(new MleImageRole(actor));
        return actor;
    }

    /**
     * Test the default constructor. The property has no media reference, and
     * it is an image property.
     */
    public void testConstructor()
    {
        MleImageProperty property = new MleImageProperty();
        assertNull(property.getProperty());
        assertTrue(property instanceof IImageProperty);
        assertTrue(property instanceof IMlePropPart);
    }

    /**
     * Test setting and getting the media reference.
     */
    public void testSetAndGetProperty()
    {
        MleImageProperty property = new MleImageProperty();
        MleImageMediaRef ref = new MleImageMediaRef();
        property.setProperty(ref);
        assertSame(ref, property.getProperty());
        property.setProperty(null);
        assertNull(property.getProperty());
    }

    /**
     * Test pushing the property to an actor. The image is read from the media
     * reference and set on the role of the actor.
     */
    public void testPush() throws Exception
    {
        MleImageProperty property = new MleImageProperty();
        property.setProperty(makeReference("push.png", 5, 4));
        TestActor actor = makeActor();
        assertTrue(property.push(actor));
        MleImageRole role = (MleImageRole)actor.getRole();
        assertNotNull(role.getImage());
        assertEquals(5, role.getImage().getWidth(null));
        assertEquals(4, role.getImage().getHeight(null));
    }

    /**
     * Test that pushing sets the bounds of the role to the size of the image.
     */
    public void testPushSetsTheBoundsOfTheRole() throws Exception
    {
        MleImageProperty property = new MleImageProperty();
        property.setProperty(makeReference("bounds.png", 12, 7));
        TestActor actor = makeActor();
        property.push(actor);
        float[] min = new float[2];
        float[] max = new float[2];
        ((MleImageRole)actor.getRole()).getBounds(min, max);
        assertEquals(0.0f, min[0], 0.0f);
        assertEquals(0.0f, min[1], 0.0f);
        assertEquals(12.0f, max[0], 0.0f);
        assertEquals(7.0f, max[1], 0.0f);
    }

    /**
     * Test that the actor has the image of the last push.
     */
    public void testPushTwice() throws Exception
    {
        MleImageProperty property = new MleImageProperty();
        TestActor actor = makeActor();
        property.setProperty(makeReference("one.png", 5, 4));
        property.push(actor);
        property.setProperty(makeReference("two.png", 9, 3));
        property.push(actor);
        assertEquals(9, ((MleImageRole)actor.getRole()).getImage().getWidth(null));
        assertEquals(3, ((MleImageRole)actor.getRole()).getImage().getHeight(null));
    }

    /**
     * Test pushing a property that has no media reference. A runtime
     * exception is thrown.
     */
    public void testPushWithoutReference()
    {
        MleImageProperty property = new MleImageProperty();
        try
        {
            property.push(makeActor());
            fail("expected MleRuntimeException");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
    }

    /**
     * Test pushing to an actor that has no role. A runtime exception is
     * thrown.
     */
    public void testPushToActorWithoutRole() throws Exception
    {
        MleImageProperty property = new MleImageProperty();
        property.setProperty(makeReference("norole.png", 5, 4));
        try
        {
            property.push(new TestActor());
            fail("expected MleRuntimeException");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
    }

    /**
     * Test pushing a media reference whose image can not be read. The role
     * does not get an image.
     */
    public void testPushOfImageThatCanNotBeRead() throws Exception
    {
        MleImageProperty property = new MleImageProperty();
        property.setProperty(makeReferenceTo(new File(m_dir, "missing.png")));
        TestActor actor = makeActor();
        property.push(actor);
        assertNull(((MleImageRole)actor.getRole()).getImage());
    }

    /**
     * Test the width and the height of an actor that has no image. They are
     * the size of the default bounds of a 2D role, 640 by 480 pixels.
     */
    public void testSizeWithoutImage()
    {
        MleImageProperty property = new MleImageProperty();
        TestActor actor = makeActor();
        assertEquals(639, property.getWidth(actor));
        assertEquals(479, property.getHeight(actor));
    }

    /**
     * Test the width and the height of an actor after the image was pushed.
     */
    public void testSizeAfterPush() throws Exception
    {
        MleImageProperty property = new MleImageProperty();
        property.setProperty(makeReference("size.png", 30, 20));
        TestActor actor = makeActor();
        property.push(actor);
        assertEquals(30, property.getWidth(actor));
        assertEquals(20, property.getHeight(actor));
    }

    /**
     * Test that the size does not depend on the media reference of the
     * property. It is read from the role of the actor.
     */
    public void testSizeComesFromTheActor() throws Exception
    {
        MleImageProperty pushing = new MleImageProperty();
        pushing.setProperty(makeReference("actor.png", 8, 6));
        TestActor actor = makeActor();
        pushing.push(actor);
        MleImageProperty other = new MleImageProperty();
        assertEquals(8, other.getWidth(actor));
        assertEquals(6, other.getHeight(actor));
    }

    /**
     * Test pulling the property. Pulling is not supported yet: the property
     * is not changed and the result is false.
     */
    public void testPull() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        MleImageProperty property = new MleImageProperty();
        property.setProperty(ref);
        assertFalse(property.pull(null));
        assertSame(ref, property.getProperty());
    }

    /**
     * Test that a property is equal to itself, and to another property that
     * has the same media reference.
     */
    public void testEqualsWithSameReference()
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        MleImageProperty a = new MleImageProperty();
        MleImageProperty b = new MleImageProperty();
        a.setProperty(ref);
        b.setProperty(ref);
        assertTrue(a.equals((IMlePropPart)a));
        assertTrue(a.equals((IMlePropPart)b));
    }

    /**
     * Test that properties with different media references are not equal.
     */
    public void testEqualsWithDifferentReference()
    {
        MleImageProperty a = new MleImageProperty();
        MleImageProperty b = new MleImageProperty();
        a.setProperty(new MleImageMediaRef());
        b.setProperty(new MleImageMediaRef());
        assertFalse(a.equals((IMlePropPart)b));
    }

    /**
     * Test that a property is not equal to a different kind of property, or
     * to null.
     */
    public void testEqualsWithOtherKindOfProperty()
    {
        MleImageProperty a = new MleImageProperty();
        a.setProperty(new MleImageMediaRef());
        IMlePropPart other = new IImageProperty()
        {
            public boolean push(IMleObject obj) { return true; }
            public boolean pull(IMleObject obj) { return true; }
            public boolean equals(IMlePropPart property) { return true; }
            public int getWidth(IMleObject obj) { return 0; }
            public int getHeight(IMleObject obj) { return 0; }
        };
        assertFalse(a.equals(other));
        assertFalse(a.equals((IMlePropPart)null));
    }

    /**
     * Test comparing properties that have no media reference. Two of them are
     * equal, and one of them is not equal to a property that has a reference.
     */
    public void testEqualsWithoutReferences()
    {
        MleImageProperty none = new MleImageProperty();
        MleImageProperty other = new MleImageProperty();
        MleImageProperty some = new MleImageProperty();
        some.setProperty(new MleImageMediaRef());
        assertTrue(none.equals((IMlePropPart)other));
        assertFalse(none.equals((IMlePropPart)some));
        assertFalse(some.equals((IMlePropPart)none));
    }
}
