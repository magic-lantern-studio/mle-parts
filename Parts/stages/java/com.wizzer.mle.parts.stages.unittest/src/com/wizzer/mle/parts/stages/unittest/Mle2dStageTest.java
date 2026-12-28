/*
 * Mle2dStageTest.java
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
package com.wizzer.mle.parts.stages.unittest;

// Import standard Java packages.
import java.awt.Color;
import java.awt.Component;
import java.awt.Dimension;
import java.awt.Graphics2D;
import java.awt.Insets;
import java.awt.image.BufferedImage;

// Import JUnit classes.
import org.junit.After;
import org.junit.Assert;
import org.junit.Assume;
import org.junit.Before;
import org.junit.Test;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.MleSize;
import com.wizzer.mle.runtime.core.MleStage;
import com.wizzer.mle.runtime.event.IMleEventCallback;
import com.wizzer.mle.runtime.event.MleEventManager;
import com.wizzer.mle.runtime.scheduler.MleTask;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.MleBounds;
import com.wizzer.mle.parts.j2d.MleBufferedImage;
import com.wizzer.mle.parts.j2d.MleRenderEngine;
import com.wizzer.mle.parts.j2d.stages.I2dStage;
import com.wizzer.mle.parts.stages.Mle2dStage;

/**
 * This class is a unit test for com.wizzer.mle.parts.stages.Mle2dStage.
 * <p>
 * A 2D stage owns a window. The window is not shown, but it can only be made
 * when the computer has a display, so the tests are skipped when there is none.
 * They use JUnit 4 for this: a JUnit 3 test can not be skipped.
 * </p>
 */
public class Mle2dStageTest
{
    // A renderer that does nothing.
    private static class TestRenderer extends MleRenderEngine
    {
        public void run() {}
    }

    private MleStageFixture m_fixture;
    private MleStageFixture.TestStage m_stage;

    @Before
    public void setUp() throws Exception
    {
        Assume.assumeTrue("needs a display", MleStageFixture.hasDisplay());
        m_fixture = new MleStageFixture();
        m_fixture.setUp();
        m_stage = m_fixture.m_stage;
    }

    @After
    public void tearDown()
    {
        if (m_fixture != null)
            m_fixture.tearDown();
    }

    @Test
    public void types()
    {
        Assert.assertTrue(m_stage instanceof MleStage);
        Assert.assertTrue(m_stage instanceof I2dStage);
    }

    @Test
    public void constructorMakesTheCurrentStage()
    {
        Assert.assertSame(m_stage, MleStage.getInstance());
    }

    @Test
    public void constructorTakesTheSizeFromThePlatformData()
    {
        MleSize size = m_stage.getSize();
        Assert.assertEquals(MleStageFixture.WIDTH, size.getWidth());
        Assert.assertEquals(MleStageFixture.HEIGHT, size.getHeight());
    }

    @Test
    public void constructorSetsTheAspectRatio()
    {
        Assert.assertEquals((float)MleStageFixture.WIDTH / MleStageFixture.HEIGHT, m_stage.aspect(), 1.0e-6f);
    }

    @Test
    public void constructorMakesTheWindowWithTheSizeOfTheStage()
    {
        Dimension size = m_stage.frame().getSize();
        Assert.assertEquals(MleStageFixture.WIDTH, size.width);
        Assert.assertEquals(MleStageFixture.HEIGHT, size.height);
        Assert.assertFalse(m_stage.frame().isVisible());
    }

    @Test
    public void constructorStartsAtTheOrigin()
    {
        Assert.assertEquals(0, m_stage.x());
        Assert.assertEquals(0, m_stage.y());
    }

    @Test
    public void constructorStartsWithNothingToBlit()
    {
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(MleBounds.INT_MAX, bounds.m_min_x);
        Assert.assertEquals(MleBounds.INT_MAX, bounds.m_min_y);
        Assert.assertEquals(MleBounds.INT_MIN, bounds.m_max_x);
        Assert.assertEquals(MleBounds.INT_MIN, bounds.m_max_y);
    }

    @Test
    public void thereIsNoPixelBufferBeforeTheFirstResize()
    {
        Assert.assertNull(m_stage.getPixelBuffer());
    }

    @Test
    public void showModeIsOnByDefault() throws Exception
    {
        // The fixture turns it off, so make a stage of our own.
        Mle2dStage stage = new Mle2dStage();
        try
        {
            Assert.assertTrue(stage.m_showMode);
        } finally
        {
            stage.dispose();
        }
    }

    @Test
    public void backgroundColorIsBlackByDefault()
    {
        Assert.assertEquals(Color.BLACK, m_stage.getBackgroundColor());
    }

    @Test
    public void setBackgroundColor()
    {
        m_stage.setBackgroundColor(Color.RED);
        Assert.assertEquals(Color.RED, m_stage.getBackgroundColor());
        Assert.assertEquals(Color.RED, m_stage.frame().getBackground());
    }

    @Test
    public void resizeMakesThePixelBuffer() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        MleBufferedImage buffer = m_stage.getPixelBuffer();
        Assert.assertNotNull(buffer);
        Assert.assertEquals(60, buffer.getWidth());
        Assert.assertEquals(40, buffer.getHeight());
        Assert.assertEquals(BufferedImage.TYPE_INT_ARGB, buffer.getType());
    }

    @Test
    public void resizeCentersTheOriginOfThePixelBuffer() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        Assert.assertEquals(30, m_stage.getPixelBuffer().m_origin_x);
        Assert.assertEquals(20, m_stage.getPixelBuffer().m_origin_y);
    }

    @Test
    public void resizeChangesTheSizeAndTheAspectRatio() throws Exception
    {
        m_stage.resize(5, 7, 200, 100);
        MleSize size = m_stage.getSize();
        Assert.assertEquals(200, size.getWidth());
        Assert.assertEquals(100, size.getHeight());
        Assert.assertEquals(2.0f, m_stage.aspect(), 1.0e-6f);
        Assert.assertEquals(5, m_stage.x());
        Assert.assertEquals(7, m_stage.y());
    }

    @Test
    public void resizeFillsThePixelBufferWithTheBackgroundColor() throws Exception
    {
        m_stage.setBackgroundColor(Color.RED);
        m_stage.resize(0, 0, 20, 10);
        Assert.assertEquals(0xFFFF0000, m_stage.getPixelBuffer().getRGB(0, 0));
        Assert.assertEquals(0xFFFF0000, m_stage.getPixelBuffer().getRGB(19, 9));
    }

    @Test
    public void resizeReplacesThePixelBuffer() throws Exception
    {
        m_stage.resize(0, 0, 20, 10);
        MleBufferedImage first = m_stage.getPixelBuffer();
        m_stage.resize(0, 0, 30, 15);
        Assert.assertNotSame(first, m_stage.getPixelBuffer());
    }

    @Test
    public void resizeMakesTheWholeBufferDirty() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(0, bounds.m_min_x);
        Assert.assertEquals(0, bounds.m_min_y);
        Assert.assertEquals(60, bounds.m_max_x);
        Assert.assertEquals(40, bounds.m_max_y);
    }

    @Test
    public void addSet()
    {
        TestRenderer renderer = new TestRenderer();
        MleTask task = m_stage.addSet(renderer, null);
        Assert.assertNotNull(task);
        Assert.assertSame(m_stage, renderer.getCallData());
        Assert.assertNull(renderer.getClientData());
        Assert.assertEquals(1, m_fixture.m_setPhase.getNumberOfTasks());
        Assert.assertSame(task, m_fixture.m_setPhase.getTask(0));
    }

    @Test
    public void addSeveralSets()
    {
        MleTask a = m_stage.addSet(new TestRenderer(), null);
        MleTask b = m_stage.addSet(new TestRenderer(), null);
        Assert.assertNotSame(a, b);
        Assert.assertEquals(2, m_fixture.m_setPhase.getNumberOfTasks());
    }

    // Make a region of the given bounds.
    private MleBounds region(int minX, int minY, int maxX, int maxY)
    {
        MleBounds bounds = new MleBounds();
        bounds.m_min_x = minX;
        bounds.m_min_y = minY;
        bounds.m_max_x = maxX;
        bounds.m_max_y = maxY;
        return bounds;
    }

    @Test
    public void dirtyRegionBeforeAnyBufferGrowsTheBounds()
    {
        // No pixel buffer, so there is no offset.
        m_stage.dirtyRegion(region(10, 20, 30, 40));
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(10, bounds.m_min_x);
        Assert.assertEquals(20, bounds.m_min_y);
        Assert.assertEquals(30, bounds.m_max_x);
        Assert.assertEquals(40, bounds.m_max_y);
    }

    @Test
    public void dirtyRegionsAreUnited()
    {
        m_stage.dirtyRegion(region(10, 20, 30, 40));
        m_stage.dirtyRegion(region(5, 25, 15, 60));
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(5, bounds.m_min_x);
        Assert.assertEquals(20, bounds.m_min_y);
        Assert.assertEquals(30, bounds.m_max_x);
        Assert.assertEquals(60, bounds.m_max_y);
    }

    @Test
    public void dirtyRegionInsideTheBoundsChangesNothing() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        // The offset is the origin of the pixel buffer, (30, 20).
        m_stage.dirtyRegion(region(-20, -10, -10, -5));
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(0, bounds.m_min_x);
        Assert.assertEquals(0, bounds.m_min_y);
        Assert.assertEquals(60, bounds.m_max_x);
        Assert.assertEquals(40, bounds.m_max_y);
    }

    @Test
    public void dirtyRegionUsesTheOriginOfThePixelBuffer() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        // Past the right and the bottom edge once the origin (30, 20) is added.
        m_stage.dirtyRegion(region(0, 0, 50, 30));
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(0, bounds.m_min_x);
        Assert.assertEquals(80, bounds.m_max_x);
        Assert.assertEquals(50, bounds.m_max_y);
    }

    @Test
    public void dirtyRegionOutsideToTheTopLeftIsIgnored() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        // After the offset the minimum is negative, so it does not grow the bounds.
        m_stage.dirtyRegion(region(-100, -100, -50, -50));
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(0, bounds.m_min_x);
        Assert.assertEquals(0, bounds.m_min_y);
        Assert.assertEquals(60, bounds.m_max_x);
        Assert.assertEquals(40, bounds.m_max_y);
    }

    // Make an image to blit onto.
    private BufferedImage target()
    {
        return new BufferedImage(120, 100, BufferedImage.TYPE_INT_ARGB);
    }

    @Test
    public void blitBeforeTheFirstResizeDoesNothing()
    {
        BufferedImage image = target();
        Graphics2D g = image.createGraphics();
        m_stage.blit(g);
        g.dispose();
        Assert.assertEquals(0, image.getRGB(0, 0));
        // The bounds are not reset.
        Assert.assertEquals(MleBounds.INT_MAX, m_stage.blitBounds().m_min_x);
    }

    @Test
    public void blitCopiesThePixelBuffer() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        m_stage.getPixelBuffer().setRGB(0, 0, 0xFFFF0000);
        BufferedImage image = target();
        Graphics2D g = image.createGraphics();
        m_stage.blit(g);
        g.dispose();
        Assert.assertEquals(0xFFFF0000, image.getRGB(0, 0));
    }

    @Test
    public void blitResetsTheBounds() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        Graphics2D g = target().createGraphics();
        m_stage.blit(g);
        g.dispose();
        MleBounds bounds = m_stage.blitBounds();
        Assert.assertEquals(MleBounds.INT_MAX, bounds.m_min_x);
        Assert.assertEquals(MleBounds.INT_MAX, bounds.m_min_y);
        Assert.assertEquals(MleBounds.INT_MIN, bounds.m_max_x);
        Assert.assertEquals(MleBounds.INT_MIN, bounds.m_max_y);
    }

    @Test
    public void blitWithNothingDirtyDoesNotDraw() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        Graphics2D g = target().createGraphics();
        m_stage.blit(g);
        // The first blit reset the bounds. Now nothing is dirty.
        m_stage.getPixelBuffer().setRGB(0, 0, 0xFF00FF00);
        BufferedImage image = target();
        Graphics2D g2 = image.createGraphics();
        m_stage.blit(g2);
        g.dispose();
        g2.dispose();
        Assert.assertEquals(0, image.getRGB(0, 0));
    }

    @Test
    public void sizeToAddsTheInsetsOfTheWindow()
    {
        m_stage.sizeTo(300, 200);
        Insets insets = m_stage.frame().getInsets();
        Dimension size = m_stage.frame().getSize();
        Assert.assertEquals(300 + insets.left + insets.right, size.width);
        Assert.assertEquals(200 + insets.top + insets.bottom, size.height);
    }

    @Test
    public void sizeToComponentUsesThePreferredSize()
    {
        Component component = new Component() {
            private static final long serialVersionUID = 1L;
            public Dimension getPreferredSize() { return new Dimension(250, 150); }
        };
        m_stage.sizeToComponent(component);
        Insets insets = m_stage.frame().getInsets();
        Dimension size = m_stage.frame().getSize();
        Assert.assertEquals(250 + insets.left + insets.right, size.width);
        Assert.assertEquals(150 + insets.top + insets.bottom, size.height);
    }

    @Test
    public void initMakesThePixelBufferAndSchedulesTheBlitter() throws Exception
    {
        m_stage.init();
        Assert.assertNotNull(m_stage.getPixelBuffer());
        Assert.assertEquals(MleStageFixture.WIDTH, m_stage.getPixelBuffer().getWidth());
        Assert.assertEquals(MleStageFixture.HEIGHT, m_stage.getPixelBuffer().getHeight());
        Assert.assertEquals(1, m_fixture.m_stagePhase.getNumberOfTasks());
        Assert.assertEquals("2D Stage Renderer", m_fixture.m_stagePhase.getTask(0).getName());
    }

    @Test
    public void initInstallsTheResizeCallback() throws Exception
    {
        m_stage.init();
        // A resize event makes a new pixel buffer of the new size.
        m_fixture.m_dispatcher.processEvent(MleEventManager.MLE_SIZE, new MleSize(60, 40),
            IMleEventCallback.MLE_EVENT_IMMEDIATE);
        Assert.assertEquals(60, m_stage.getPixelBuffer().getWidth());
        Assert.assertEquals(40, m_stage.getPixelBuffer().getHeight());
        Assert.assertEquals(60, m_stage.getSize().getWidth());
    }

    @Test
    public void disposeClosesTheWindow() throws Exception
    {
        m_stage.sizeTo(100, 100);
        Assert.assertTrue(m_stage.frame().isDisplayable());
        m_stage.dispose();
        Assert.assertFalse(m_stage.frame().isDisplayable());
    }

    @Test
    public void blitAfterDisposeDoesNothing() throws Exception
    {
        m_stage.resize(0, 0, 60, 40);
        m_stage.dispose();
        BufferedImage image = target();
        Graphics2D g = image.createGraphics();
        m_stage.getPixelBuffer().setRGB(0, 0, 0xFFFF0000);
        m_stage.blit(g);
        g.dispose();
        Assert.assertEquals(0, image.getRGB(0, 0));
    }
}
