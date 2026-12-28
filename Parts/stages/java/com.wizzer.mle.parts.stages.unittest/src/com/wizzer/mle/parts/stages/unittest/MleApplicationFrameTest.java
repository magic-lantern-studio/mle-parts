/*
 * MleApplicationFrameTest.java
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
import java.awt.Dimension;
import java.awt.Graphics;
import java.awt.Insets;
import java.awt.Toolkit;
import java.awt.event.WindowEvent;
import java.awt.event.WindowListener;
import java.util.ArrayList;
import java.util.List;

// Import JUnit classes.
import org.junit.After;
import org.junit.Assert;
import org.junit.Assume;
import org.junit.Before;
import org.junit.Test;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.MleTitle;
import com.wizzer.mle.runtime.core.MleSize;
import com.wizzer.mle.runtime.event.MleEvent;
import com.wizzer.mle.runtime.event.MleEventCallback;
import com.wizzer.mle.runtime.event.MleEventDispatcher;
import com.wizzer.mle.runtime.event.MleEventManager;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.stages.MleApplicationFrame;

/**
 * This class is a unit test for com.wizzer.mle.parts.stages.MleApplicationFrame.
 * <p>
 * The frame is an AWT window. The tests do not show it, but it can only be made
 * when the computer has a display, so the tests are skipped when there is none.
 * They use JUnit 4 for this: a JUnit 3 test can not be skipped.
 * </p>
 */
public class MleApplicationFrameTest
{
    // A callback that records the events that it gets.
    private static class Recorder extends MleEventCallback
    {
        final List<MleEvent> m_events = new ArrayList<MleEvent>();

        public boolean dispatch(MleEvent event, Object clientData)
        {
            m_events.add(event);
            return true;
        }
    }

    // A frame that records that it was painted.
    private static class PaintingFrame extends MleApplicationFrame
    {
        private static final long serialVersionUID = 1L;
        int m_painted = 0;

        PaintingFrame() { super(); }

        public void paint(Graphics g) { m_painted++; }
    }

    private MleEventDispatcher m_oldDispatcher;
    private MleEventDispatcher m_dispatcher;
    private MleApplicationFrame m_frame;

    @Before
    public void setUp()
    {
        Assume.assumeTrue("needs a display", MleStageFixture.hasDisplay());
        MleTitle title = MleTitle.getInstance();
        m_oldDispatcher = title.m_theDispatcher;
        m_dispatcher = new MleEventDispatcher();
        title.m_theDispatcher = m_dispatcher;
    }

    @After
    public void tearDown()
    {
        if (m_frame != null)
            m_frame.dispose();
        if (m_dispatcher != null)
            MleTitle.getInstance().m_theDispatcher = m_oldDispatcher;
    }

    // Install a recorder for the event.
    private Recorder record(int event) throws Exception
    {
        Recorder recorder = new Recorder();
        m_dispatcher.installEventCB(event, recorder, null);
        return recorder;
    }

    @Test
    public void defaultSizes()
    {
        Assert.assertEquals(640, MleApplicationFrame.DEFAULT_WIDTH);
        Assert.assertEquals(480, MleApplicationFrame.DEFAULT_HEIGHT);
    }

    @Test
    public void defaultConstructor()
    {
        m_frame = new MleApplicationFrame();
        Assert.assertEquals(640, m_frame.getWidth());
        Assert.assertEquals(480, m_frame.getHeight());
        Assert.assertEquals("MleApplicationFrame v1.0", m_frame.getTitle());
    }

    @Test
    public void constructorWithName()
    {
        m_frame = new MleApplicationFrame("My Title");
        Assert.assertEquals("My Title", m_frame.getTitle());
        Assert.assertEquals(640, m_frame.getWidth());
        Assert.assertEquals(480, m_frame.getHeight());
    }

    @Test
    public void constructorWithNameAndSize()
    {
        m_frame = new MleApplicationFrame("Sized", 320, 200);
        Assert.assertEquals("Sized", m_frame.getTitle());
        Assert.assertEquals(320, m_frame.getWidth());
        Assert.assertEquals(200, m_frame.getHeight());
    }

    @Test
    public void frameIsNotShown()
    {
        m_frame = new MleApplicationFrame("Hidden", 100, 100);
        Assert.assertFalse(m_frame.isVisible());
    }

    @Test
    public void backgroundIsBlackByDefault()
    {
        m_frame = new MleApplicationFrame("Black", 100, 100);
        Assert.assertEquals(Color.BLACK, m_frame.getBackgroundColor());
        Assert.assertEquals(Color.BLACK, m_frame.getBackground());
    }

    @Test
    public void setBackgroundColor()
    {
        m_frame = new MleApplicationFrame("Color", 100, 100);
        m_frame.setBackgroundColor(Color.BLUE);
        Assert.assertEquals(Color.BLUE, m_frame.getBackgroundColor());
        Assert.assertEquals(Color.BLUE, m_frame.getBackground());
    }

    @Test
    public void centerPutsTheFrameInTheMiddleOfTheScreen()
    {
        m_frame = new MleApplicationFrame("Centered", 200, 100);
        Dimension screen = Toolkit.getDefaultToolkit().getScreenSize();
        Assert.assertEquals((screen.width - 200) / 2, m_frame.getX());
        Assert.assertEquals((screen.height - 100) / 2, m_frame.getY());
    }

    @Test
    public void centerAfterChangingTheSize()
    {
        m_frame = new MleApplicationFrame("Centered", 200, 100);
        m_frame.setSize(400, 300);
        m_frame.center();
        Dimension screen = Toolkit.getDefaultToolkit().getScreenSize();
        Assert.assertEquals((screen.width - 400) / 2, m_frame.getX());
        Assert.assertEquals((screen.height - 300) / 2, m_frame.getY());
    }

    @Test
    public void toFrameCoordAddsTheInsets()
    {
        m_frame = new MleApplicationFrame("Insets", 100, 100);
        Insets insets = m_frame.getInsets();
        float[] coord = { 10.0f, 20.0f };
        m_frame.toFrameCoord(coord);
        Assert.assertEquals(10.0f + insets.left, coord[0], 0.0f);
        Assert.assertEquals(20.0f + insets.top, coord[1], 0.0f);
    }

    @Test
    public void updatePaintsTheFrame()
    {
        PaintingFrame frame = new PaintingFrame();
        m_frame = frame;
        frame.update(null);
        Assert.assertEquals(1, frame.m_painted);
    }

    @Test
    public void paintDispatchesAPaintEvent() throws Exception
    {
        Recorder paint = record(MleEventManager.MLE_PAINT);
        Recorder size = record(MleEventManager.MLE_SIZE);
        m_frame = new MleApplicationFrame("Paint", 100, 100);
        m_frame.paint(null);
        Assert.assertEquals(1, paint.m_events.size());
        Assert.assertEquals(0, size.m_events.size());
    }

    @Test
    public void paintAfterAResizeDispatchesASizeEvent() throws Exception
    {
        Recorder paint = record(MleEventManager.MLE_PAINT);
        Recorder size = record(MleEventManager.MLE_SIZE);
        m_frame = new MleApplicationFrame("Resize", 100, 100);
        m_frame.setSize(300, 200);
        m_frame.paint(null);
        Assert.assertEquals(0, paint.m_events.size());
        Assert.assertEquals(1, size.m_events.size());
        MleSize newSize = (MleSize)size.m_events.get(0).getCallData();
        Assert.assertEquals(300, newSize.getWidth());
        Assert.assertEquals(200, newSize.getHeight());
    }

    @Test
    public void paintAfterTheResizeDispatchesAPaintEvent() throws Exception
    {
        Recorder paint = record(MleEventManager.MLE_PAINT);
        Recorder size = record(MleEventManager.MLE_SIZE);
        m_frame = new MleApplicationFrame("Resize", 100, 100);
        m_frame.setSize(300, 200);
        m_frame.paint(null);
        m_frame.paint(null);
        Assert.assertEquals(1, size.m_events.size());
        Assert.assertEquals(1, paint.m_events.size());
    }

    @Test
    public void closingTheWindowDispatchesAQuitEvent() throws Exception
    {
        Recorder quit = record(MleEventManager.MLE_QUIT);
        m_frame = new MleApplicationFrame("Quit", 100, 100);
        WindowListener[] listeners = m_frame.getWindowListeners();
        Assert.assertEquals(1, listeners.length);
        listeners[0].windowClosing(new WindowEvent(m_frame, WindowEvent.WINDOW_CLOSING));
        Assert.assertEquals(1, quit.m_events.size());
    }
}
