/*
 * MleBufferedImageTest.java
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
import java.awt.Color;
import java.awt.Graphics2D;
import java.awt.Image;
import java.awt.image.BufferedImage;
import java.awt.image.IndexColorModel;
import java.io.File;
import java.io.IOException;
import javax.imageio.ImageIO;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.MleBufferedImage;

/**
 * This class is a unit test for com.wizzer.mle.parts.j2d.MleBufferedImage.
 * <p>
 * The tests make small images and write them to temporary files. They do not
 * need a display.
 * </p>
 */
public class MleBufferedImageTest extends TestCase
{
    private File m_png;

    protected void setUp() throws IOException
    {
        // A 4 by 3 image with a red pixel at (1,2) and the rest blue.
        BufferedImage image = new BufferedImage(4, 3, BufferedImage.TYPE_INT_RGB);
        Graphics2D g = image.createGraphics();
        g.setColor(Color.BLUE);
        g.fillRect(0, 0, 4, 3);
        g.dispose();
        image.setRGB(1, 2, 0xFF0000);
        m_png = File.createTempFile("mleparts", ".png");
        ImageIO.write(image, "png", m_png);
    }

    protected void tearDown()
    {
        m_png.delete();
    }

    /**
     * Test that the class is a buffered image.
     */
    public void testIsABufferedImage()
    {
        assertTrue(new MleBufferedImage(1, 1, BufferedImage.TYPE_INT_ARGB) instanceof BufferedImage);
    }

    /**
     * Test the constructor that takes a size and a type. The origin is (0,0).
     */
    public void testSizeAndTypeConstructor()
    {
        MleBufferedImage image = new MleBufferedImage(20, 10, BufferedImage.TYPE_INT_ARGB);
        assertEquals(20, image.getWidth());
        assertEquals(10, image.getHeight());
        assertEquals(BufferedImage.TYPE_INT_ARGB, image.getType());
        assertEquals(0, image.m_origin_x);
        assertEquals(0, image.m_origin_y);
    }

    /**
     * Test the constructor that takes an indexed color model.
     */
    public void testIndexColorModelConstructor()
    {
        byte[] r = { 0, (byte)255 };
        byte[] g = { 0, (byte)255 };
        byte[] b = { 0, (byte)255 };
        IndexColorModel cm = new IndexColorModel(1, 2, r, g, b);
        MleBufferedImage image = new MleBufferedImage(8, 8, BufferedImage.TYPE_BYTE_BINARY, cm);
        assertEquals(8, image.getWidth());
        assertEquals(BufferedImage.TYPE_BYTE_BINARY, image.getType());
        assertEquals(0, image.m_origin_x);
        assertEquals(0, image.m_origin_y);
    }

    /**
     * Test the constructor that takes a color model and a raster.
     */
    public void testRasterConstructor()
    {
        BufferedImage source = new BufferedImage(6, 5, BufferedImage.TYPE_INT_ARGB);
        MleBufferedImage image = new MleBufferedImage(source.getColorModel(), source.getRaster(),
            source.isAlphaPremultiplied(), null);
        assertEquals(6, image.getWidth());
        assertEquals(5, image.getHeight());
        assertEquals(0, image.m_origin_x);
        assertEquals(0, image.m_origin_y);
    }

    /**
     * Test setting the origin.
     */
    public void testSetOrigin()
    {
        MleBufferedImage image = new MleBufferedImage(2, 2, BufferedImage.TYPE_INT_ARGB);
        image.m_origin_x = -3;
        image.m_origin_y = 7;
        assertEquals(-3, image.m_origin_x);
        assertEquals(7, image.m_origin_y);
    }

    /**
     * Test that disposing of an image does not change it.
     */
    public void testDispose()
    {
        MleBufferedImage image = new MleBufferedImage(2, 2, BufferedImage.TYPE_INT_ARGB);
        image.setRGB(0, 0, 0xFF123456);
        image.dispose();
        assertEquals(0xFF123456, image.getRGB(0, 0));
    }

    /**
     * Test loading an image from a file name.
     */
    public void testBlockingLoadFromPath()
    {
        Image image = MleBufferedImage.blockingLoad(m_png.getPath());
        assertNotNull(image);
        assertEquals(4, image.getWidth(null));
        assertEquals(3, image.getHeight(null));
    }

    /**
     * Test loading an image from a URL.
     */
    public void testBlockingLoadFromUrl() throws Exception
    {
        Image image = MleBufferedImage.blockingLoad(m_png.toURI().toURL());
        assertNotNull(image);
        assertEquals(4, image.getWidth(null));
        assertEquals(3, image.getHeight(null));
    }

    /**
     * Test loading a file that is not there. The result is null.
     */
    public void testBlockingLoadOfMissingFile()
    {
        File missing = new File(m_png.getParentFile(), "mleparts-missing-" + System.nanoTime() + ".png");
        assertNull(MleBufferedImage.blockingLoad(missing.getPath()));
    }

    /**
     * Test loading a file that is not an image. The result is null.
     */
    public void testBlockingLoadOfBadFile() throws IOException
    {
        File bad = File.createTempFile("mleparts", ".png");
        try
        {
            java.nio.file.Files.write(bad.toPath(), "this is not an image".getBytes("UTF-8"));
            assertNull(MleBufferedImage.blockingLoad(bad.getPath()));
        } finally
        {
            bad.delete();
        }
    }

    /**
     * Test waiting for an image that has loaded.
     */
    public void testWaitForImage()
    {
        Image image = java.awt.Toolkit.getDefaultToolkit().getImage(m_png.getPath());
        assertTrue(MleBufferedImage.waitForImage(image));
        assertEquals(4, image.getWidth(null));
    }

    /**
     * Test making a buffered image from an image. The default type has an
     * alpha channel.
     */
    public void testMakeBufferedImage()
    {
        Image image = MleBufferedImage.blockingLoad(m_png.getPath());
        MleBufferedImage buffered = MleBufferedImage.makeBufferedImage(image);
        assertNotNull(buffered);
        assertEquals(4, buffered.getWidth());
        assertEquals(3, buffered.getHeight());
        assertEquals(BufferedImage.TYPE_INT_ARGB, buffered.getType());
        assertEquals(0, buffered.m_origin_x);
        assertEquals(0, buffered.m_origin_y);
    }

    /**
     * Test that the pixels are copied into the buffered image.
     */
    public void testMakeBufferedImageCopiesPixels()
    {
        Image image = MleBufferedImage.blockingLoad(m_png.getPath());
        MleBufferedImage buffered = MleBufferedImage.makeBufferedImage(image);
        assertEquals(0xFFFF0000, buffered.getRGB(1, 2));
        assertEquals(0xFF0000FF, buffered.getRGB(0, 0));
        assertEquals(0xFF0000FF, buffered.getRGB(3, 2));
    }

    /**
     * Test making a buffered image of a given type.
     */
    public void testMakeBufferedImageWithType()
    {
        Image image = MleBufferedImage.blockingLoad(m_png.getPath());
        MleBufferedImage buffered = MleBufferedImage.makeBufferedImage(image, BufferedImage.TYPE_INT_RGB);
        assertNotNull(buffered);
        assertEquals(BufferedImage.TYPE_INT_RGB, buffered.getType());
        assertEquals(0xFFFF0000, buffered.getRGB(1, 2));
    }

    /**
     * Test making a buffered image from an image that can not be loaded.
     * The result is null.
     */
    public void testMakeBufferedImageOfMissingImage()
    {
        File missing = new File(m_png.getParentFile(), "mleparts-missing-" + System.nanoTime() + ".png");
        Image image = java.awt.Toolkit.getDefaultToolkit().getImage(missing.getPath());
        assertNull(MleBufferedImage.makeBufferedImage(image));
    }
}
