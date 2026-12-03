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
//  For information concerning this header file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

#ifndef __PARTS_TESTMEDIAREF_H_
#define __PARTS_TESTMEDIAREF_H_

// Include system header files.
#include <string.h>
#include <string>

// Include Magic Lantern header files.
#include "mle/mlMalloc.h"
#include "mle/MleMediaRef.h"

/**
 * A media reference of class T whose references are added by the test, as
 * load() adds them from a workprint or a playprint.
 */
template <class T>
class TestMediaRef : public T
{
  public:
    /** Add a reference to the file, after the others. */
    void addReference(const std::string &file)
    {
        MleMediaLoadReference *ref =
            (MleMediaLoadReference *)mlMalloc(sizeof(MleMediaLoadReference));
        ref->flags = 0;
        ref->bufsiz = file.size();
        ref->buffer = (char *)mlMalloc(file.size() + 1);
        strcpy(ref->buffer, file.c_str());
        ref->next = NULL;

        MleMediaLoadReference **last = &this->m_references;
        while (*last != NULL)
            last = &(*last)->next;
        *last = ref;
        this->m_numReferences++;
    }
};

#endif /* __PARTS_TESTMEDIAREF_H_ */
