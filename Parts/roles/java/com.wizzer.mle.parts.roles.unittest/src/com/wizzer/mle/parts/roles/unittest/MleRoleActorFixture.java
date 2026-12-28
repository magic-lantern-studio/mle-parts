/*
 * MleRoleActorFixture.java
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
import java.io.ByteArrayInputStream;

// Import Magic Lantern Runtime Engine classes.
import com.wizzer.mle.runtime.core.IMleProp;
import com.wizzer.mle.runtime.core.MleActor;
import com.wizzer.mle.runtime.core.MleRuntimeException;

/**
 * This class holds an actor that does nothing. The tests of the roles use it,
 * because a role needs an actor.
 */
public class MleRoleActorFixture
{
    /**
     * An actor that does nothing.
     */
    public static class Actor extends MleActor
    {
        public void init() throws MleRuntimeException {}
        public void dispose() throws MleRuntimeException {}
        public Object getProperty(String name) throws MleRuntimeException { return null; }
        public void setProperty(String name, IMleProp property) throws MleRuntimeException {}
        public void setPropertyArray(String name, int length, int nElements, ByteArrayInputStream value)
            throws MleRuntimeException {}
    }

    // Hide the default constructor.
    private MleRoleActorFixture() {}
}
