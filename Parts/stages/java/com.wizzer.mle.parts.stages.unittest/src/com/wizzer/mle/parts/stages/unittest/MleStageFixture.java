/*
 * MleStageFixture.java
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
import java.awt.GraphicsEnvironment;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.MleTitle;
import com.wizzer.mle.runtime.core.MleStage;
import com.wizzer.mle.runtime.event.MleEventDispatcher;
import com.wizzer.mle.runtime.scheduler.MlePhase;
import com.wizzer.mle.runtime.scheduler.MleScheduler;

// Import Magic Lantern Parts classes.
import com.wizzer.mle.parts.MleBounds;
import com.wizzer.mle.parts.j2d.MleJ2dPlatformData;
import com.wizzer.mle.parts.stages.MleApplicationFrame;
import com.wizzer.mle.parts.stages.Mle2dStage;

/**
 * This class sets up the environment that a 2D stage needs, and takes it down
 * again. It is not a test.
 * <p>
 * A 2D stage reads its size from the platform data of the title, adds its tasks
 * to the scheduler of the title, and installs callbacks in the event dispatcher
 * of the title. It also owns a window. The window is made but is not shown, and
 * it can only be made if the computer has a display. Tests that use this
 * fixture check {@link #hasDisplay()} first.
 * </p>
 */
public class MleStageFixture
{
    /** The width of the stage in pixels. */
    public static final int WIDTH = 100;
    /** The height of the stage in pixels. */
    public static final int HEIGHT = 80;

    /**
     * A stage that gives the tests access to its window and its blit bounds,
     * which are protected.
     */
    public static class TestStage extends Mle2dStage
    {
        public MleApplicationFrame frame() { return m_windowFrame; }
        public MleBounds blitBounds() { return m_curBlitBounds; }
        public int x() { return m_x; }
        public int y() { return m_y; }
        public float aspect() { return m_aspect; }
    }

    /** The scheduler of the title. */
    public MleScheduler m_scheduler;
    /** The event dispatcher of the title. */
    public MleEventDispatcher m_dispatcher;
    /** The phase of the scheduler that runs the sets. */
    public MlePhase m_setPhase;
    /** The phase of the scheduler that runs the stage. */
    public MlePhase m_stagePhase;
    /** The stage. */
    public TestStage m_stage;

    // The state of the title before the fixture.
    private Object m_oldPlatformData;
    private MleScheduler m_oldScheduler;
    private MleEventDispatcher m_oldDispatcher;
    private MlePhase m_oldSetPhase;
    private MlePhase m_oldStagePhase;

    // A stage that can be cleared, because the singleton is protected.
    private static class StageReset extends MleStage
    {
        static void clear()
        {
            g_theStage = null;
        }
    }

    /**
     * Test whether the computer has a display. The stage can not be made
     * without one.
     *
     * @return <b>true</b> is returned if there is a display.
     */
    public static boolean hasDisplay()
    {
        return !GraphicsEnvironment.isHeadless();
    }

    /**
     * Set up the title and the stage. The stage has no offscreen buffer yet.
     *
     * @throws Exception If the stage can not be made.
     */
    public void setUp() throws Exception
    {
        MleTitle title = MleTitle.getInstance();
        m_oldPlatformData = title.m_platformData;
        m_oldScheduler = title.m_theScheduler;
        m_oldDispatcher = title.m_theDispatcher;
        m_oldSetPhase = MleTitle.g_theSetPhase;
        m_oldStagePhase = MleTitle.g_theStagePhase;

        MleJ2dPlatformData data = new MleJ2dPlatformData();
        data.m_width = WIDTH;
        data.m_height = HEIGHT;
        title.m_platformData = data;

        m_setPhase = new MlePhase("Set");
        m_stagePhase = new MlePhase("Stage");
        MleTitle.g_theSetPhase = m_setPhase;
        MleTitle.g_theStagePhase = m_stagePhase;
        m_scheduler = new MleScheduler();
        m_scheduler.addPhase(m_setPhase);
        m_scheduler.addPhase(m_stagePhase);
        title.m_theScheduler = m_scheduler;
        m_dispatcher = new MleEventDispatcher();
        title.m_theDispatcher = m_dispatcher;

        // Make the stage. It is the current stage, and it is not shown.
        StageReset.clear();
        m_stage = new TestStage();
        m_stage.m_showMode = false;
    }

    /**
     * Take down the title and the stage.
     */
    public void tearDown()
    {
        try
        {
            if (m_stage != null)
                m_stage.dispose();
        } catch (Exception ex)
        {
            // Nothing more can be done.
        }
        StageReset.clear();
        MleTitle title = MleTitle.getInstance();
        title.m_platformData = m_oldPlatformData;
        title.m_theScheduler = m_oldScheduler;
        title.m_theDispatcher = m_oldDispatcher;
        MleTitle.g_theSetPhase = m_oldSetPhase;
        MleTitle.g_theStagePhase = m_oldStagePhase;
    }
}
