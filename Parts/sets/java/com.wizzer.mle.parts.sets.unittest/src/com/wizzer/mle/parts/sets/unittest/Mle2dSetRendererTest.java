/*
 * Mle2dSetRendererTest.java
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
import java.awt.image.BufferedImage;
import java.util.ArrayList;
import java.util.List;

// Import JUnit classes.
import org.junit.After;
import org.junit.Assert;
import org.junit.Assume;
import org.junit.Before;
import org.junit.Test;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.MleRuntimeException;
import com.wizzer.mle.runtime.core.MleSet;
import com.wizzer.mle.runtime.scheduler.MleTask;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.j2d.MleBufferedImage;
import com.wizzer.mle.parts.j2d.MleRenderEngine;
import com.wizzer.mle.parts.roles.Mle2dRole;
import com.wizzer.mle.parts.roles.MleImageRole;
import com.wizzer.mle.parts.sets.Mle2dSet;
import com.wizzer.mle.parts.sets.Mle2dSetRenderer;

/**
 * This class is a unit test for com.wizzer.mle.parts.sets.Mle2dSetRenderer.
 * <p>
 * The renderer draws the roles of a set into the pixel buffer of the stage. The
 * tests that run it set up a title and a stage with {@link MleSetFixture}. The
 * stage owns a window, which can only be made when the computer has a display,
 * so those tests are skipped when there is none. They use JUnit 4 for this: a
 * JUnit 3 test can not be skipped.
 * </p>
 */
public class Mle2dSetRendererTest
{
    // A role that records when it is drawn, and into which buffer.
    private static class RecordingRole extends Mle2dRole
    {
        final String m_name;
        final List<String> m_log;
        MleBufferedImage m_lastBuffer = null;

        RecordingRole(String name, List<String> log)
        {
            super();
            m_name = name;
            m_log = log;
        }

        public void draw(MleBufferedImage buffer)
        {
            m_lastBuffer = buffer;
            m_log.add(m_name);
        }
    }

    private MleSetFixture m_fixture;

    // Set up the title and the stage, if there is a display.
    private void needStage() throws Exception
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

    // Make a renderer for the set, as the set does.
    private Mle2dSetRenderer rendererFor(Mle2dSet set)
    {
        Mle2dSetRenderer renderer = new Mle2dSetRenderer();
        renderer.setCallData(m_fixture.m_stage);
        renderer.setClientData(set);
        return renderer;
    }

    @Test
    public void isARenderEngine()
    {
        Mle2dSetRenderer renderer = new Mle2dSetRenderer();
        Assert.assertTrue(renderer instanceof MleRenderEngine);
        Assert.assertTrue(renderer instanceof Thread);
        Assert.assertNull(renderer.getCallData());
        Assert.assertNull(renderer.getClientData());
    }

    @Test
    public void namedRenderer()
    {
        Assert.assertEquals("2D renderer", new Mle2dSetRenderer("2D renderer").getName());
    }

    @Test
    public void addedToTheStage() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        // The set made a renderer and added it to the stage.
        Assert.assertEquals(1, m_fixture.m_setPhase.getNumberOfTasks());
        Mle2dSetRenderer renderer = new Mle2dSetRenderer();
        MleTask task = m_fixture.m_stage.addSet(renderer, set);
        Assert.assertNotNull(task);
        Assert.assertSame(m_fixture.m_stage, renderer.getCallData());
        Assert.assertSame(set, renderer.getClientData());
        Assert.assertEquals(2, m_fixture.m_setPhase.getNumberOfTasks());
    }

    @Test
    public void runWithoutRoles() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        rendererFor(set).run();
    }

    @Test
    public void runDrawsTheRolesInOrder() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        List<String> log = new ArrayList<String>();
        set.attachRoles(null, new RecordingRole("a", log));
        set.attachRoles(null, new RecordingRole("b", log));
        set.attachRoles(null, new RecordingRole("c", log));
        rendererFor(set).run();
        Assert.assertEquals("[a, b, c]", log.toString());
    }

    @Test
    public void runDrawsIntoThePixelBufferOfTheStage() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        List<String> log = new ArrayList<String>();
        RecordingRole role = new RecordingRole("a", log);
        set.attachRoles(null, role);
        rendererFor(set).run();
        Assert.assertSame(m_fixture.m_stage.getPixelBuffer(), role.m_lastBuffer);
    }

    @Test
    public void runDrawsTheRolesEachTime() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        List<String> log = new ArrayList<String>();
        set.attachRoles(null, new RecordingRole("a", log));
        Mle2dSetRenderer renderer = rendererFor(set);
        renderer.run();
        renderer.run();
        renderer.run();
        Assert.assertEquals(3, log.size());
    }

    @Test
    public void runDrawsOnlyTheRolesOfItsSet() throws Exception
    {
        needStage();
        Mle2dSet one = new Mle2dSet();
        Mle2dSet two = new Mle2dSet();
        List<String> log = new ArrayList<String>();
        one.attachRoles(null, new RecordingRole("one", log));
        two.attachRoles(null, new RecordingRole("two", log));
        rendererFor(two).run();
        Assert.assertEquals("[two]", log.toString());
    }

    @Test
    public void runDoesNotDrawADetachedRole() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        List<String> log = new ArrayList<String>();
        RecordingRole a = new RecordingRole("a", log);
        RecordingRole b = new RecordingRole("b", log);
        set.attachRoles(null, a);
        set.attachRoles(null, b);
        set.detach(a);
        rendererFor(set).run();
        Assert.assertEquals("[b]", log.toString());
    }

    @Test
    public void runShowsTheImageOfARole() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        MleImageRole role = new MleImageRole();
        BufferedImage image = new BufferedImage(5, 4, BufferedImage.TYPE_INT_ARGB);
        for (int x = 0; x < 5; x++)
            for (int y = 0; y < 4; y++)
                image.setRGB(x, y, 0xFF3050A0);
        role.setImage(image);
        set.attachRoles(null, role);
        rendererFor(set).run();
        MleBufferedImage buffer = m_fixture.m_stage.getPixelBuffer();
        Assert.assertEquals(0xFF3050A0, buffer.getRGB(0, 0));
        Assert.assertEquals(0xFF3050A0, buffer.getRGB(4, 3));
    }

    @Test
    public void imageIsSeenThroughTheImageBufferOfTheSet() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        MleImageRole role = new MleImageRole();
        BufferedImage image = new BufferedImage(3, 3, BufferedImage.TYPE_INT_ARGB);
        for (int x = 0; x < 3; x++)
            for (int y = 0; y < 3; y++)
                image.setRGB(x, y, 0xFF00AA00);
        role.setImage(image);
        set.attachRoles(null, role);
        rendererFor(set).run();
        // The set shares the pixels of the stage.
        Assert.assertEquals(0xFF00AA00, m_fixture.m_stage.getPixelBuffer().getRGB(1, 1));
    }

    @Test
    public void runInAThread() throws Exception
    {
        needStage();
        Mle2dSet set = new Mle2dSet();
        List<String> log = new ArrayList<String>();
        set.attachRoles(null, new RecordingRole("a", log));
        Mle2dSetRenderer renderer = rendererFor(set);
        renderer.start();
        renderer.join(5000);
        Assert.assertEquals(1, log.size());
    }
}
