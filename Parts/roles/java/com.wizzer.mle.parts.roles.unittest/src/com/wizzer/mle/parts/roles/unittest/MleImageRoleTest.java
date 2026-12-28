/*
 * MleImageRoleTest.java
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
import java.awt.Image;
import java.awt.image.BufferedImage;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.MleActor;
import com.wizzer.mle.runtime.core.MleRole;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.MleBufferedImage;
import com.wizzer.mle.parts.j2d.roles.I2dRole;
import com.wizzer.mle.parts.roles.Mle2dRole;
import com.wizzer.mle.parts.roles.MleImageRole;

/**
 * This class is a unit test for com.wizzer.mle.parts.roles.MleImageRole.
 * <p>
 * The tests make small images in memory. They do not need a display.
 * </p>
 */
public class MleImageRoleTest extends TestCase
{
    // Make a solid image.
    private BufferedImage makeImage(int width, int height, int rgb)
    {
        BufferedImage image = new BufferedImage(width, height, BufferedImage.TYPE_INT_ARGB);
        for (int x = 0; x < width; x++)
            for (int y = 0; y < height; y++)
                image.setRGB(x, y, rgb);
        return image;
    }

    /**
     * Test that an image role is a 2D role.
     */
    public void testTypes()
    {
        MleImageRole role = new MleImageRole();
        assertTrue(role instanceof Mle2dRole);
        assertTrue(role instanceof MleRole);
        assertTrue(role instanceof I2dRole);
    }

    /**
     * Test the default constructor. The role has no image.
     */
    public void testDefaultConstructor()
    {
        MleImageRole role = new MleImageRole();
        assertNull(role.getImage());
        assertNull(role.getActor());
    }

    /**
     * Test the constructor that takes an actor. The role is attached to the
     * actor.
     */
    public void testActorConstructor()
    {
        MleRoleActorFixture.Actor actor = new MleRoleActorFixture.Actor();
        MleImageRole role = new MleImageRole(actor);
        assertNull(role.getImage());
        assertSame(actor, role.getActor());
        assertSame(role, actor.getRole());
    }

    /**
     * Test initializing the role. Nothing changes.
     */
    public void testInit()
    {
        MleImageRole role = new MleImageRole();
        role.init();
        assertNull(role.getImage());
    }

    /**
     * Test setting the image. The role keeps a copy of the image as an
     * Magic Lantern buffered image.
     */
    public void testSetImage()
    {
        MleImageRole role = new MleImageRole();
        role.setImage(makeImage(5, 4, 0xFF3050A0));
        Image image = role.getImage();
        assertNotNull(image);
        assertTrue(image instanceof MleBufferedImage);
        assertEquals(5, image.getWidth(null));
        assertEquals(4, image.getHeight(null));
    }

    /**
     * Test that the role has its own copy of the image.
     */
    public void testSetImageMakesACopy()
    {
        MleImageRole role = new MleImageRole();
        BufferedImage source = makeImage(5, 4, 0xFF3050A0);
        role.setImage(source);
        assertNotSame(source, role.getImage());
        source.setRGB(0, 0, 0xFFFFFFFF);
        assertEquals(0xFF3050A0, ((MleBufferedImage)role.getImage()).getRGB(0, 0));
    }

    /**
     * Test that setting the image sets the bounds of the role to the size
     * of the image.
     */
    public void testSetImageSetsTheBounds()
    {
        MleImageRole role = new MleImageRole();
        role.setImage(makeImage(30, 20, 0xFF000000));
        float[] min = new float[2];
        float[] max = new float[2];
        role.getBounds(min, max);
        assertEquals(0.0f, min[0], 0.0f);
        assertEquals(0.0f, min[1], 0.0f);
        assertEquals(30.0f, max[0], 0.0f);
        assertEquals(20.0f, max[1], 0.0f);
    }

    /**
     * Test that the last image that was set is the one that the role has.
     */
    public void testSetImageTwice()
    {
        MleImageRole role = new MleImageRole();
        role.setImage(makeImage(5, 4, 0xFF000000));
        role.setImage(makeImage(9, 3, 0xFF000000));
        assertEquals(9, role.getImage().getWidth(null));
        float[] min = new float[2];
        float[] max = new float[2];
        role.getBounds(min, max);
        assertEquals(9.0f, max[0], 0.0f);
        assertEquals(3.0f, max[1], 0.0f);
    }

    /**
     * Test setting no image. Nothing is thrown, and the bounds of the role
     * are not changed.
     */
    public void testSetNullImage()
    {
        MleImageRole role = new MleImageRole();
        role.setImage(null);
        float[] min = new float[2];
        float[] max = new float[2];
        role.getBounds(min, max);
        assertEquals(639.0f, max[0], 0.0f);
        assertEquals(479.0f, max[1], 0.0f);
    }

    /**
     * Test drawing a role that has no image. The buffer is not changed.
     */
    public void testDrawWithoutImage()
    {
        MleBufferedImage buffer = new MleBufferedImage(10, 10, BufferedImage.TYPE_INT_ARGB);
        new MleImageRole().draw(buffer);
        assertEquals(0, buffer.getRGB(2, 2));
    }

    /**
     * Test drawing the image of the role. The image is drawn at the top left
     * corner of the buffer.
     */
    public void testDraw()
    {
        MleImageRole role = new MleImageRole();
        role.setImage(makeImage(5, 4, 0xFF3050A0));
        MleBufferedImage buffer = new MleBufferedImage(10, 10, BufferedImage.TYPE_INT_ARGB);
        role.draw(buffer);
        assertEquals(0xFF3050A0, buffer.getRGB(0, 0));
        assertEquals(0xFF3050A0, buffer.getRGB(4, 3));
        // Outside of the image the buffer is not changed.
        assertEquals(0, buffer.getRGB(5, 0));
        assertEquals(0, buffer.getRGB(0, 4));
        assertEquals(0, buffer.getRGB(9, 9));
    }

    /**
     * Test that drawing again draws the image again.
     */
    public void testDrawTwice()
    {
        MleImageRole role = new MleImageRole();
        role.setImage(makeImage(2, 2, 0xFF102030));
        MleBufferedImage first = new MleBufferedImage(4, 4, BufferedImage.TYPE_INT_ARGB);
        MleBufferedImage second = new MleBufferedImage(4, 4, BufferedImage.TYPE_INT_ARGB);
        role.draw(first);
        role.draw(second);
        assertEquals(0xFF102030, first.getRGB(1, 1));
        assertEquals(0xFF102030, second.getRGB(1, 1));
    }
}
