/*
 * MleImageMediaRefTest.java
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
package com.wizzer.mle.parts.mrefs.unittest;

// Import standard Java packages.
import java.awt.Image;
import java.awt.image.BufferedImage;
import java.io.File;
import java.io.IOException;
import java.nio.file.Files;
import javax.imageio.ImageIO;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.IMleMediaRef;
import com.wizzer.mle.runtime.core.MleMediaRef;
import com.wizzer.mle.runtime.core.MleMediaRefConverter;
import com.wizzer.mle.runtime.core.MleRuntimeException;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.mrefs.IImageMediaRef;
import com.wizzer.mle.parts.mrefs.MleImageMediaRef;

/**
 * This class is a unit test for com.wizzer.mle.parts.mrefs.MleImageMediaRef.
 * <p>
 * The tests write small images to a temporary directory, register the file
 * name as the media of the reference, and read the image back. They do not need
 * a display.
 * </p>
 */
public class MleImageMediaRefTest extends TestCase
{
    private File m_dir;

    protected void setUp() throws IOException
    {
        m_dir = Files.createTempDirectory("mlemrefs").toFile();
    }

    protected void tearDown()
    {
        File[] files = m_dir.listFiles();
        if (files != null)
            for (File f : files)
                f.delete();
        m_dir.delete();
    }

    // Write a 5 by 4 image in the given format to a file with the given name.
    private File writeImage(String name, String format) throws IOException
    {
        BufferedImage image = new BufferedImage(5, 4, BufferedImage.TYPE_INT_RGB);
        for (int x = 0; x < 5; x++)
            for (int y = 0; y < 4; y++)
                image.setRGB(x, y, 0x3050A0);
        File file = new File(m_dir, name);
        assertTrue(ImageIO.write(image, format, file));
        return file;
    }

    // Register the path of a file as the media of the reference.
    private void register(MleImageMediaRef ref, File file)
    {
        byte[] media = file.getPath().getBytes();
        assertTrue(ref.registerMedia(0, media.length, media));
    }

    // Assert that the image is the 5 by 4 test image.
    private void assertTestImage(Image image)
    {
        assertNotNull(image);
        assertEquals(5, image.getWidth(null));
        assertEquals(4, image.getHeight(null));
    }

    /**
     * Test the default constructor. The reference is a media reference and an
     * image media reference, and it has a converter.
     */
    public void testConstructor()
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        assertTrue(ref instanceof MleMediaRef);
        assertTrue(ref instanceof IMleMediaRef);
        assertTrue(ref instanceof IImageMediaRef);
        assertNotNull(ref.getMediaRefConverter());
    }

    /**
     * Test reading when no media is registered. The result is null.
     */
    public void testReadWithoutMedia() throws MleRuntimeException
    {
        assertNull(new MleImageMediaRef().read());
    }

    /**
     * Test reading a PNG image.
     */
    public void testReadPng() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("picture.png", "png"));
        assertTestImage(ref.read());
    }

    /**
     * Test reading a GIF image.
     */
    public void testReadGif() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("picture.gif", "gif"));
        assertTestImage(ref.read());
    }

    /**
     * Test reading a JPEG image with the extension <code>.jpg</code>.
     */
    public void testReadJpg() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("picture.jpg", "jpg"));
        assertTestImage(ref.read());
    }

    /**
     * Test reading a JPEG image with the extension <code>.jpeg</code>.
     */
    public void testReadJpeg() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("picture.jpeg", "jpg"));
        assertTestImage(ref.read());
    }

    /**
     * Test that the pixels of the image are the ones that were written.
     */
    public void testReadKeepsThePixels() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("pixels.png", "png"));
        Image image = ref.read();
        BufferedImage buffered = com.wizzer.mle.parts.j2d.MleBufferedImage.makeBufferedImage(image);
        assertEquals(0xFF3050A0, buffered.getRGB(2, 2));
    }

    /**
     * Test that a file name with an unknown extension is not loaded, even if
     * the file holds an image.
     */
    public void testReadOfUnknownExtension() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("picture.bmp", "bmp"));
        assertNull(ref.read());
    }

    /**
     * Test that a file name without an extension is not loaded.
     */
    public void testReadWithoutExtension() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("picture", "png"));
        assertNull(ref.read());
    }

    /**
     * Test that the extension is compared in lower case. A name that ends in
     * <code>.PNG</code> is not loaded.
     */
    public void testReadOfUpperCaseExtension() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("picture.PNG", "png"));
        assertNull(ref.read());
    }

    /**
     * Test reading a file that is not there. The result is null.
     */
    public void testReadOfMissingFile() throws MleRuntimeException
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, new File(m_dir, "missing.png"));
        assertNull(ref.read());
    }

    /**
     * Test reading a file that is not an image. The result is null.
     */
    public void testReadOfFileThatIsNotAnImage() throws Exception
    {
        File file = new File(m_dir, "text.png");
        Files.write(file.toPath(), "this is not an image".getBytes("UTF-8"));
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, file);
        assertNull(ref.read());
    }

    /**
     * Test that a reference reads the first media that was registered.
     */
    public void testReadUsesTheFirstMedia() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("first.png", "png"));
        register(ref, new File(m_dir, "second-is-missing.png"));
        assertTestImage(ref.read());
    }

    /**
     * Test that the same reference can be read more than once.
     */
    public void testReadTwice() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("again.png", "png"));
        assertTestImage(ref.read());
        assertTestImage(ref.read());
    }

    /**
     * Test that clearing the registry removes the media.
     */
    public void testReadAfterClearingTheRegistry() throws Exception
    {
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, writeImage("cleared.png", "png"));
        assertNotNull(ref.read());
        ref.clearRegistry();
        assertNull(ref.read());
    }

    /**
     * Test that a converter can decide where the file is. This converter takes
     * a short name and finds the file in the temporary directory.
     */
    public void testReadWithCustomConverter() throws Exception
    {
        writeImage("found.png", "png");
        final String dir = m_dir.getPath();
        MleImageMediaRef ref = new MleImageMediaRef();
        ref.setMediaRefConverter(new MleMediaRefConverter()
        {
            public String getFilename() throws MleRuntimeException
            {
                m_converted = true;
                return dir + File.separator + new String((byte[])m_reference) + ".png";
            }
        });
        byte[] media = "found".getBytes();
        ref.registerMedia(0, media.length, media);
        assertTestImage(ref.read());
    }

    /**
     * Test that nothing is loaded when the converter says that the conversion
     * is not complete, even though the file is there.
     */
    public void testReadWhenConversionIsNotComplete() throws Exception
    {
        File file = writeImage("notyet.png", "png");
        MleImageMediaRef ref = new MleImageMediaRef();
        ref.setMediaRefConverter(new MleMediaRefConverter()
        {
            public String getFilename() throws MleRuntimeException
            {
                return new String((byte[])m_reference);
            }

            public boolean conversionComplete() throws MleRuntimeException
            {
                return false;
            }
        });
        register(ref, file);
        assertNull(ref.read());
    }

    /**
     * Test that the converter is given the registered media as its reference.
     */
    public void testConverterGetsTheMedia() throws Exception
    {
        File file = writeImage("reference.png", "png");
        MleImageMediaRef ref = new MleImageMediaRef();
        register(ref, file);
        ref.read();
        MleMediaRefConverter converter = ref.getMediaRefConverter();
        assertTrue(converter.getReference() instanceof byte[]);
        assertEquals(file.getPath(), new String((byte[])converter.getReference()));
    }

    /**
     * Test registering media. The reference keeps its own copy of the bytes.
     */
    public void testRegisterMediaCopiesTheBytes() throws Exception
    {
        File file = writeImage("copy.png", "png");
        MleImageMediaRef ref = new MleImageMediaRef();
        byte[] media = file.getPath().getBytes();
        ref.registerMedia(7, media.length, media);
        java.util.Arrays.fill(media, (byte)'x');
        assertTestImage(ref.read());
        MleMediaRef.MleMediaRefBuffer buffer = ref.getNextMediaRef(null);
        assertEquals(7, ref.getMediaRefFlags(buffer));
        assertEquals(file.getPath().length(), ref.getMediaRefBufferSize(buffer));
    }
}
