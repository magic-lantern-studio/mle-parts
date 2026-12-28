/*
 * MleImageActorTest.java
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
package com.wizzer.mle.parts.actors.unittest;

// Import standard Java packages.
import java.awt.image.BufferedImage;
import java.io.ByteArrayInputStream;
import java.io.File;
import java.io.IOException;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;
import javax.imageio.ImageIO;

// Import JUnit classes.
import junit.framework.TestCase;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.IMleProp;
import com.wizzer.mle.runtime.core.MleActor;
import com.wizzer.mle.runtime.core.MleRuntimeException;
import com.wizzer.mle.runtime.event.IMlePropChangeListener;
import com.wizzer.mle.runtime.event.MlePropChangeEvent;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.actors.MleImageActor;
import com.wizzer.mle.parts.j2d.actors.IImageActor;
import com.wizzer.mle.parts.mrefs.MleImageMediaRef;
import com.wizzer.mle.parts.props.MleImageProperty;
import com.wizzer.mle.parts.roles.MleImageRole;

/**
 * This class is a unit test for com.wizzer.mle.parts.actors.MleImageActor.
 * <p>
 * The tests use real image files, which are made in a temporary directory, and
 * a real image role. The property that the loader reads from a Digital Playprint
 * (a media reference type) is not tested, because it needs a Digital Playprint.
 * </p>
 */
public class MleImageActorTest extends TestCase
{
    private File m_dir;

    protected void setUp() throws IOException
    {
        m_dir = Files.createTempDirectory("mleactors").toFile();
    }

    protected void tearDown()
    {
        File[] files = m_dir.listFiles();
        if (files != null)
            for (File f : files)
                f.delete();
        m_dir.delete();
    }

    // Make an image file of the given size, and return its path.
    private String makeImage(String name, int width, int height) throws IOException
    {
        BufferedImage image = new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
        File file = new File(m_dir, name);
        assertTrue(ImageIO.write(image, "png", file));
        return file.getPath();
    }

    // Make a property whose value is the given text, with the given type.
    private static IMleProp property(final String text, final int type)
    {
        final byte[] data = text.getBytes();
        return new IMleProp()
        {
            public int getType() { return type; }
            public int getLength() { return data.length; }
            public ByteArrayInputStream getStream() { return new ByteArrayInputStream(data); }
        };
    }

    // Make a property that names an image file.
    private static IMleProp fileProperty(String path)
    {
        return property(path, IMleProp.PROP_TYPE_UNKNOWN);
    }

    // Make an actor that has an image role.
    private MleImageActor makeActor() throws Exception
    {
        MleImageActor actor = new MleImageActor();
        actor.attachRole(new MleImageRole(actor));
        return actor;
    }

    // Get the width of the bounds of the role of an actor.
    private static int roleWidth(MleImageActor actor)
    {
        float[] min = new float[2];
        float[] max = new float[2];
        ((MleImageRole)actor.getRole()).getBounds(min, max);
        return (int)(max[0] - min[0]);
    }

    /**
     * Test the types of the actor.
     */
    public void testTypes() throws Exception
    {
        MleImageActor actor = new MleImageActor();
        assertTrue(actor instanceof MleActor);
        assertTrue(actor instanceof IImageActor);
    }

    /**
     * Test the constructor. The actor has no image property and no role.
     */
    public void testConstructor() throws Exception
    {
        MleImageActor actor = new MleImageActor();
        assertNull(actor.filename);
        assertNull(actor.getRole());
    }

    /**
     * Test that getProperty gives no property before one is set.
     */
    public void testGetPropertyBeforeSet() throws Exception
    {
        assertNull(new MleImageActor().getProperty("filename"));
    }

    /**
     * Test that getProperty throws for a name that the actor does not have.
     */
    public void testGetPropertyUnknownName() throws Exception
    {
        try
        {
            new MleImageActor().getProperty("width");
            fail("Expected MleRuntimeException.");
        } catch (MleRuntimeException ex)
        {
            assertTrue(ex.getMessage().indexOf("width") >= 0);
        }
    }

    /**
     * Test that getProperty throws for a null name.
     */
    public void testGetPropertyNullName() throws Exception
    {
        try
        {
            new MleImageActor().getProperty(null);
            fail("Expected MleRuntimeException.");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
    }

    /**
     * Test setProperty with the name of an image file. The actor makes an image
     * property that has a media reference to the file.
     */
    public void testSetPropertyFilename() throws Exception
    {
        MleImageActor actor = makeActor();
        String path = makeImage("a.png", 8, 6);
        actor.setProperty("filename", fileProperty(path));
        assertNotNull(actor.filename);
        assertSame(actor.filename, actor.getProperty("filename"));
        assertTrue(actor.filename.getProperty() instanceof MleImageMediaRef);
    }

    /**
     * Test that the media reference of the property reads the image of the file.
     */
    public void testSetPropertyReadsTheImage() throws Exception
    {
        MleImageActor actor = makeActor();
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        MleImageMediaRef ref = (MleImageMediaRef)actor.filename.getProperty();
        assertNotNull(ref.read());
        assertEquals(8, ref.read().getWidth(null));
        assertEquals(6, ref.read().getHeight(null));
    }

    /**
     * Test that setting the property does not touch the role. The image is
     * pushed to the role by init. Until then the actor has the default
     * bounds of its role.
     */
    public void testSetPropertyDoesNotPush() throws Exception
    {
        MleImageActor actor = makeActor();
        int width = roleWidth(actor);
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        assertNull(((MleImageRole)actor.getRole()).getImage());
        assertEquals(width, actor.getWidth());
        assertTrue(width != 8);
    }

    /**
     * Test that setting the property again replaces the image property.
     */
    public void testSetPropertyTwice() throws Exception
    {
        MleImageActor actor = makeActor();
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        MleImageProperty first = actor.filename;
        actor.setProperty("filename", fileProperty(makeImage("b.png", 20, 10)));
        assertNotSame(first, actor.filename);
        MleImageMediaRef ref = (MleImageMediaRef)actor.filename.getProperty();
        assertEquals(20, ref.read().getWidth(null));
    }

    /**
     * Test that the listeners of the property are told when it is set. The
     * old and the new values are not given.
     */
    public void testSetPropertyNotifiesTheListeners() throws Exception
    {
        MleImageActor actor = makeActor();
        final List<MlePropChangeEvent> events = new ArrayList<MlePropChangeEvent>();
        actor.addPropertyChangeListener("filename", new IMlePropChangeListener()
        {
            public void propChangedEvent(MlePropChangeEvent event) { events.add(event); }
        });
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        assertEquals(1, events.size());
        assertEquals("filename", events.get(0).getPropertyName());
        assertNull(events.get(0).getOldValue());
        assertNull(events.get(0).getNewValue());
        assertSame(actor, events.get(0).getSource());
    }

    /**
     * Test that a listener of another property is not told.
     */
    public void testSetPropertyOnlyNotifiesItsListeners() throws Exception
    {
        MleImageActor actor = makeActor();
        final int[] calls = { 0 };
        actor.addPropertyChangeListener("other", new IMlePropChangeListener()
        {
            public void propChangedEvent(MlePropChangeEvent event) { calls[0]++; }
        });
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        assertEquals(0, calls[0]);
    }

    /**
     * Test that setProperty throws for a name that the actor does not have.
     */
    public void testSetPropertyUnknownName() throws Exception
    {
        MleImageActor actor = makeActor();
        try
        {
            actor.setProperty("width", fileProperty(makeImage("a.png", 8, 6)));
            fail("Expected MleRuntimeException.");
        } catch (MleRuntimeException ex)
        {
            assertTrue(ex.getMessage().indexOf("width") >= 0);
        }
        assertNull(actor.filename);
    }

    /**
     * Test that setProperty throws for a null name.
     */
    public void testSetPropertyNullName() throws Exception
    {
        MleImageActor actor = makeActor();
        try
        {
            actor.setProperty(null, fileProperty(makeImage("a.png", 8, 6)));
            fail("Expected MleRuntimeException.");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
    }

    /**
     * Test that setPropertyArray is not supported.
     */
    public void testSetPropertyArray() throws Exception
    {
        try
        {
            new MleImageActor().setPropertyArray("filename", 4, 1, new ByteArrayInputStream(new byte[4]));
            fail("Expected MleRuntimeException.");
        } catch (MleRuntimeException ex)
        {
            assertTrue(ex.getMessage().indexOf("filename") >= 0);
        }
    }

    /**
     * Test init. It pushes the image to the role, so the actor has the size
     * of the image.
     */
    public void testInitPushesTheImageToTheRole() throws Exception
    {
        MleImageActor actor = makeActor();
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        actor.init();
        assertEquals(8, actor.getWidth());
        assertEquals(6, actor.getHeight());
        MleImageRole role = (MleImageRole)actor.getRole();
        assertNotNull(role.getImage());
        assertEquals(8, role.getImage().getWidth(null));
    }

    /**
     * Test that the size follows the image that is set last.
     */
    public void testInitAfterSettingTheFilenameAgain() throws Exception
    {
        MleImageActor actor = makeActor();
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        actor.init();
        actor.setProperty("filename", fileProperty(makeImage("b.png", 20, 10)));
        // Still the old image until it is pushed.
        assertEquals(8, actor.getWidth());
        actor.init();
        assertEquals(20, actor.getWidth());
        assertEquals(10, actor.getHeight());
    }

    /**
     * Test init when the file of the image does not exist. The role is not
     * given an image, and the size of the actor does not change.
     */
    public void testInitWithAMissingFile() throws Exception
    {
        MleImageActor actor = makeActor();
        int width = roleWidth(actor);
        actor.setProperty("filename", fileProperty(new File(m_dir, "missing.png").getPath()));
        actor.init();
        assertNull(((MleImageRole)actor.getRole()).getImage());
        assertEquals(width, actor.getWidth());
    }

    /**
     * Test init when the actor has no role. The carrier refuses it.
     */
    public void testInitWithoutARole() throws Exception
    {
        MleImageActor actor = new MleImageActor();
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        try
        {
            actor.init();
            fail("Expected MleRuntimeException.");
        } catch (MleRuntimeException ex)
        {
            // Expected.
        }
    }

    /**
     * Test init when the filename was never set. There is no image to push,
     * so nothing happens.
     */
    public void testInitWithoutAFilename() throws Exception
    {
        MleImageActor actor = makeActor();
        actor.init();
        assertNull(((MleImageRole)actor.getRole()).getImage());
    }

    /**
     * Test that an actor whose filename was never set has no size.
     */
    public void testSizeWithoutAFilename() throws Exception
    {
        MleImageActor actor = makeActor();
        assertEquals(0, actor.getWidth());
        assertEquals(0, actor.getHeight());
        // Also without a role.
        assertEquals(0, new MleImageActor().getWidth());
        assertEquals(0, new MleImageActor().getHeight());
    }

    /**
     * Test that dispose does nothing wrong, also before init.
     */
    public void testDispose() throws Exception
    {
        MleImageActor actor = makeActor();
        actor.dispose();
        actor.setProperty("filename", fileProperty(makeImage("a.png", 8, 6)));
        actor.init();
        actor.dispose();
        assertEquals(8, actor.getWidth());
    }
}
