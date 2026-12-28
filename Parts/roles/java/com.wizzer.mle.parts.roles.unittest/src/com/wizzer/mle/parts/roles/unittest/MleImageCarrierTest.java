/*
 * MleImageCarrierTest.java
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
import java.awt.image.BufferedImage;
import java.io.File;
import java.io.IOException;
import java.lang.reflect.Constructor;
import java.lang.reflect.Method;
import java.lang.reflect.Modifier;
import java.nio.file.Files;
import javax.imageio.ImageIO;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.MleMediaRef;
import com.wizzer.mle.runtime.core.MleRuntimeException;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.mrefs.MleImageMediaRef;
import com.wizzer.mle.parts.roles.MleImageCarrier;
import com.wizzer.mle.parts.roles.MleImageRole;

/**
 * This class is a unit test for com.wizzer.mle.parts.roles.MleImageCarrier.
 * <p>
 * The carrier reads an image from a media reference and sets it on a role. The
 * tests write small images to a temporary directory, and register the file name
 * as the media of an image media reference. They do not need a display.
 * </p>
 */
public class MleImageCarrierTest extends TestCase
{
    private File m_dir;

    protected void setUp() throws IOException
    {
        m_dir = Files.createTempDirectory("mleroles").toFile();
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

    /**
     * Test setting the image of a role from a media reference.
     */
    public void testSet() throws Exception
    {
        MleImageRole role = new MleImageRole();
        assertTrue(MleImageCarrier.set(role, makeReference("set.png", 5, 4)));
        assertNotNull(role.getImage());
        assertEquals(5, role.getImage().getWidth(null));
        assertEquals(4, role.getImage().getHeight(null));
    }

    /**
     * Test that setting the image sets the bounds of the role.
     */
    public void testSetSetsTheBounds() throws Exception
    {
        MleImageRole role = new MleImageRole();
        MleImageCarrier.set(role, makeReference("bounds.png", 12, 7));
        float[] min = new float[2];
        float[] max = new float[2];
        role.getBounds(min, max);
        assertEquals(12.0f, max[0], 0.0f);
        assertEquals(7.0f, max[1], 0.0f);
    }

    /**
     * Test setting the image when the image can not be read. The result is
     * false, and the role is not changed.
     */
    public void testSetOfImageThatCanNotBeRead() throws Exception
    {
        MleImageRole role = new MleImageRole();
        assertFalse(MleImageCarrier.set(role, makeReferenceTo(new File(m_dir, "missing.png"))));
        assertNull(role.getImage());
    }

    /**
     * Test setting the image from a media reference that has no media. The
     * result is false.
     */
    public void testSetOfReferenceWithoutMedia() throws Exception
    {
        MleImageRole role = new MleImageRole();
        assertFalse(MleImageCarrier.set(role, new MleImageMediaRef()));
        assertNull(role.getImage());
    }

    /**
     * Test setting the image of a null role. A runtime exception is thrown.
     */
    public void testSetOfNullRole() throws Exception
    {
        try
        {
            MleImageCarrier.set(null, makeReference("nullrole.png", 5, 4));
            fail("expected MleRuntimeException");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
    }

    /**
     * Test setting the image from a null media reference. A runtime exception
     * is thrown.
     */
    public void testSetOfNullReference()
    {
        try
        {
            MleImageCarrier.set(new MleImageRole(), null);
            fail("expected MleRuntimeException");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
    }

    /**
     * Test the width and the height of a role that has no image. They come
     * from the default bounds of a 2D role.
     */
    public void testSizeWithoutImage()
    {
        MleImageRole role = new MleImageRole();
        assertEquals(639, MleImageCarrier.getWidth(role));
        assertEquals(479, MleImageCarrier.getHeight(role));
    }

    /**
     * Test the width and the height of a role after the image was set.
     */
    public void testSizeAfterSet() throws Exception
    {
        MleImageRole role = new MleImageRole();
        MleImageCarrier.set(role, makeReference("size.png", 30, 20));
        assertEquals(30, MleImageCarrier.getWidth(role));
        assertEquals(20, MleImageCarrier.getHeight(role));
    }

    /**
     * Test that the size is made from the bounds, so a role with other bounds
     * has another size. The size is cut to a whole number.
     */
    public void testSizeComesFromTheBounds()
    {
        MleImageRole role = new MleImageRole();
        role.setBounds(new float[] { 10.0f, 20.0f }, new float[] { 110.9f, 70.2f });
        assertEquals(100, MleImageCarrier.getWidth(role));
        assertEquals(50, MleImageCarrier.getHeight(role));
    }

    /**
     * Test that the carrier can not be instantiated: it only has static
     * methods, and its constructor is hidden.
     */
    public void testIsUtilityClass() throws Exception
    {
        Constructor<?>[] constructors = MleImageCarrier.class.getDeclaredConstructors();
        assertEquals(1, constructors.length);
        assertTrue(Modifier.isPrivate(constructors[0].getModifiers()));
        for (Method m : MleImageCarrier.class.getDeclaredMethods())
            assertTrue(m.getName(), Modifier.isStatic(m.getModifiers()));
    }
}
