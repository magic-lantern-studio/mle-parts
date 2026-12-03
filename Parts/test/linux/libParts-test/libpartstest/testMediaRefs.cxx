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

// The Inventor media references read the file their first reference names:
// MleImageMediaRef with FreeImage, Mle3dModelMediaRef with SoDB::readAll.
// The color map and texture map references are not implemented (read always
// gives NULL), so they are tested only for not failing on what they are given.
//
// A media reference is given its references by load(), from a workprint (a
// workprint flavor) or a playprint (runtime). The tests add them directly,
// through a subclass, so they run the same in every flavor; a workprint
// flavor also tests load() with workprint entries.

// Include system header files.
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fstream>
#include <iterator>
#include <string>

// Include Google Test header files.
#include "gtest/gtest.h"

// Include Inventor header files.
#include <Inventor/nodes/SoSeparator.h>

// Include Magic Lantern header files.
#include "mle/mlMalloc.h"
#include "mle/imagmref.h"
#include "mle/3dmodelm.h"
#include "mle/3dcomapm.h"
#include "mle/3dtexmpm.h"
#ifdef MLE_DIGITAL_WORKPRINT
#include "mle/DwpMediaRef.h"
#endif

#include "fixtures.h"

namespace {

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

/** The test media, and files made from them for each run. */
class MediaRefTest : public ::testing::Test
{
  protected:
    static std::string s_dir;

    static void SetUpTestSuite()
    {
        char dir[] = "/tmp/partsmediaXXXXXX";
        ASSERT_NE(mkdtemp(dir), nullptr);
        s_dir = dir;
        write("empty", "");
        write("text.txt", "This is not an image and not a model.\n");
        // The PNG signature and part of its header, and the model cut
        // inside the cube.
        write("truncated.png", contents(media("image4x3.png")).substr(0, 40));
        std::string model = contents(media("twoshapes.iv"));
        write("truncated.iv", model.substr(0, model.find("width 2") + 5));
    }

    static void TearDownTestSuite()
    {
        for (const char *name : { "empty", "text.txt", "truncated.png", "truncated.iv" })
            unlink(file(name).c_str());
        rmdir(s_dir.c_str());
    }

    /** A file of the test media. */
    static std::string media(const char *name)
    {
        return std::string(PARTS_TEST_MEDIA) + "/" + name;
    }

    /** A file made for this run. */
    static std::string file(const char *name)
    {
        return s_dir + "/" + name;
    }

    static std::string contents(const std::string &path)
    {
        std::ifstream in(path, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(in), {});
    }

    static void write(const char *name, const std::string &data)
    {
        std::ofstream out(file(name), std::ios::binary);
        out << data;
    }

    /** The image the reference reads, or NULL; *ok is what read returned. */
    static FIBITMAP *readImage(const std::string &path, MlBoolean *ok = NULL)
    {
        TestMediaRef<MleImageMediaRef> ref;
        ref.addReference(path);
        FIBITMAP *image = (FIBITMAP *)&ref;  // Not NULL: read must set it.
        MlBoolean status = ref.read(image);
        if (ok != NULL)
            *ok = status;
        return image;
    }

    /** The model the reference reads, or NULL. */
    static SoSeparator *readModel(const std::string &path)
    {
        TestMediaRef<Mle3dModelMediaRef> ref;
        ref.addReference(path);
        return (SoSeparator *)ref.read();
    }
};

std::string MediaRefTest::s_dir;

// MleImageMediaRef.

TEST_F(MediaRefTest, AnImageIsRead)
{
    MlBoolean ok = FALSE;
    FIBITMAP *image = readImage(media("image4x3.png"), &ok);
    ASSERT_TRUE(ok);
    ASSERT_NE(image, nullptr);
    EXPECT_EQ(FreeImage_GetWidth(image), 4u);
    EXPECT_EQ(FreeImage_GetHeight(image), 3u);
    EXPECT_EQ(FreeImage_GetBPP(image), 24u);
    FreeImage_Unload(image);
}

TEST_F(MediaRefTest, AnImageThatIsNotThereIsNotRead)
{
    MlBoolean ok = TRUE;
    EXPECT_EQ(readImage(file("missing.png"), &ok), nullptr);
    EXPECT_FALSE(ok);
}

TEST_F(MediaRefTest, AnEmptyFileIsNotReadAsAnImage)
{
    MlBoolean ok = TRUE;
    EXPECT_EQ(readImage(file("empty"), &ok), nullptr);
    EXPECT_FALSE(ok);
}

TEST_F(MediaRefTest, AFileOfAnotherKindIsNotReadAsAnImage)
{
    MlBoolean ok = TRUE;
    EXPECT_EQ(readImage(file("text.txt"), &ok), nullptr);
    EXPECT_FALSE(ok);
    EXPECT_EQ(readImage(media("twoshapes.iv"), &ok), nullptr);
    EXPECT_FALSE(ok);
}

TEST_F(MediaRefTest, ATruncatedImageIsNotRead)
{
    MlBoolean ok = TRUE;
    EXPECT_EQ(readImage(file("truncated.png"), &ok), nullptr);
    EXPECT_FALSE(ok);
}

TEST_F(MediaRefTest, AnImageReferenceWithNoEntriesReadsNothing)
{
    TestMediaRef<MleImageMediaRef> ref;
    FIBITMAP *image = (FIBITMAP *)&ref;
    EXPECT_FALSE(ref.read(image));
    EXPECT_EQ(image, nullptr);
}

TEST_F(MediaRefTest, AnImageReferenceWithNoConverterReadsNothing)
{
    TestMediaRef<MleImageMediaRef> ref;
    ref.addReference(media("image4x3.png"));
    ref.setConverter(NULL);
    FIBITMAP *image = (FIBITMAP *)&ref;
    EXPECT_FALSE(ref.read(image));
    EXPECT_EQ(image, nullptr);
}

TEST_F(MediaRefTest, AnImageIsReadAgainWithNoGrowthOfTheHeap)
{
    FreeImage_Unload(readImage(media("image4x3.png")));
    size_t before = heapBytesInUse();
    for (int i = 0; i < 200; i++)
    {
        TestMediaRef<MleImageMediaRef> *ref = new TestMediaRef<MleImageMediaRef>;
        ref->addReference(media("image4x3.png"));
        for (int j = 0; j < 2; j++)
        {
            FIBITMAP *image = NULL;
            ASSERT_TRUE(ref->read(image));
            FreeImage_Unload(image);
        }
        delete ref;
    }
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

// Mle3dModelMediaRef.

TEST_F(MediaRefTest, AModelIsRead)
{
    SoSeparator *model = readModel(media("twoshapes.iv"));
    ASSERT_NE(model, nullptr);
    model->ref();
    // readAll gives the one separator of the file, or a separator around
    // the nodes of the file.
    SoNode *root = model->getNumChildren() == 1 ? model->getChild(0) : model;
    ASSERT_TRUE(root->isOfType(SoSeparator::getClassTypeId()));
    EXPECT_EQ(((SoSeparator *)root)->getNumChildren(), 4);
    model->unref();
}

TEST_F(MediaRefTest, AModelThatIsNotThereIsNotRead)
{
    EXPECT_EQ(readModel(file("missing.iv")), nullptr);
}

TEST_F(MediaRefTest, AFileOfAnotherKindIsNotReadAsAModel)
{
    EXPECT_EQ(readModel(file("text.txt")), nullptr);
    EXPECT_EQ(readModel(media("image4x3.png")), nullptr);
}

TEST_F(MediaRefTest, ATruncatedModelIsNotRead)
{
    EXPECT_EQ(readModel(file("truncated.iv")), nullptr);
}

// An empty file has no Inventor header, and Coin does not read it.
TEST_F(MediaRefTest, AnEmptyFileIsNotReadAsAModel)
{
    EXPECT_EQ(readModel(file("empty")), nullptr);
}

TEST_F(MediaRefTest, AModelReferenceWithNoEntriesReadsNothing)
{
    TestMediaRef<Mle3dModelMediaRef> ref;
    EXPECT_EQ(ref.read(), nullptr);
}

TEST_F(MediaRefTest, AModelIsReadAgainWithNoGrowthOfTheHeap)
{
    readModel(media("twoshapes.iv"))->unref();
    size_t before = heapBytesInUse();
    for (int i = 0; i < 200; i++)
    {
        TestMediaRef<Mle3dModelMediaRef> *ref = new TestMediaRef<Mle3dModelMediaRef>;
        ref->addReference(media("twoshapes.iv"));
        for (int j = 0; j < 2; j++)
        {
            SoSeparator *model = (SoSeparator *)ref->read();
            ASSERT_NE(model, nullptr);
            model->ref();
            model->unref();
        }
        delete ref;
    }
    EXPECT_LT(heapGrowthSince(before), kHeapNoise);
}

// Mle3dColorMapMediaRef and Mle3dTextureMapMediaRef are not implemented:
// read gives NULL, and must not fail on a reference, on no reference or on
// no converter.

template <class T>
void expectNothingIsRead(const std::string &path)
{
    TestMediaRef<T> withReference;
    withReference.addReference(path);
    EXPECT_EQ(withReference.read(), nullptr);

    TestMediaRef<T> withNoEntries;
    EXPECT_EQ(withNoEntries.read(), nullptr);

    TestMediaRef<T> withNoConverter;
    withNoConverter.addReference(path);
    withNoConverter.setConverter(NULL);
    EXPECT_EQ(withNoConverter.read(), nullptr);
}

TEST_F(MediaRefTest, AColorMapReferenceReadsNothing)
{
    expectNothingIsRead<Mle3dColorMapMediaRef>(media("image4x3.png"));
}

TEST_F(MediaRefTest, ATextureMapReferenceReadsNothing)
{
    expectNothingIsRead<Mle3dTextureMapMediaRef>(media("image4x3.png"));
}

#ifdef MLE_DIGITAL_WORKPRINT
// load() takes the entries of a workprint, with the environment variables of
// their file names expanded, and unload() and the destructor free them.
TEST_F(MediaRefTest, AReferenceLoadedFromWorkprintEntriesIsRead)
{
    setenv("PARTS_TEST_MEDIA", PARTS_TEST_MEDIA, 1);
    char label[] = "model";
    char filename[] = "$PARTS_TEST_MEDIA/twoshapes.iv";
    MleDwpMediaRefTargetMedia entry;
    entry.m_flags = 0;
    entry.m_label = label;
    entry.m_filename = filename;

    Mle3dModelMediaRef *ref = new Mle3dModelMediaRef;
    ASSERT_TRUE(ref->load(1, &entry));
    SoSeparator *model = (SoSeparator *)ref->read();
    ASSERT_NE(model, nullptr);
    model->ref();
    model->unref();
    ref->unload();
    EXPECT_EQ(ref->read(), nullptr);
    delete ref;
}
#endif /* MLE_DIGITAL_WORKPRINT */

}  // namespace
