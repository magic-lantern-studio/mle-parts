// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2000-2025 Wizzer Works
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

#ifndef __MLE_PROPDEF_H_
#define __MLE_PROPDEF_H_

/* Precaution to avoid an error easily made by the application programmer. */
#ifdef PROPERTY_API
#error Leave the internal PROPERTY_API define alone.
#endif /* PROPERTY_API */

/*
  On MSWindows platforms, one of these defines must always be set when
  building application programs:

   - "MLE_PROPERTY_DLL", when the application programmer is using the
     library in the form of a dynamic link library (DLL)

   - "MLE_NOT_PROPERTY_DLL", when the application programmer is using the
     library in the form of a static object library (LIB)

  Note that either MLE_PROPERTY_DLL or MLE_NOT_PROPERTY_DLL _must_ be defined by
  the application programmer on MSWindows platforms, or else the
  #error statement will hit. Set up one or the other of these two
  defines in your compiler environment according to how the library
  was built -- as a DLL (use "MLE_PROPERTY_DLL") or as a LIB (use
  "MLE_NOT_PROPERTY_DLL").

  (Setting up defines for the compiler is typically done by either
  adding something like "/DMLE_PROPERTY_DLL" to the compiler's argument
  line (for command-line build processes), or by adding the define to
  the list of preprocessor symbols in your IDE GUI (in the MSVC IDE,
  this is done from the "Project"->"Settings" menu, choose the "C/C++"
  tab, then "Preprocessor" from the dropdown box and add the
  appropriate define)).

  It is extremely important that the application programmer uses the
  correct define, as using "MLE_NOT_PROPERTY_DLL" when "MLE_PROPERTY_DLL" is
  correct is likely to cause mysterious crashes.
 */

// Magic Lantern export rules.
# ifdef PROPERTY_EXPORTS
#   ifdef MLE_MAKE_DLL
#     define PROPERTY_API __declspec(dllexport)
#   endif /* MLE_MAKE_DLL */
# else /* ! PROPERTY_EXPORTS */
#   ifdef MLE_PROPERTY_DLL
#     define PROPERTY_API __declspec(dllimport)
#   else /* ! MLE_PROPERTY_DLL */
#     ifndef MLE_NOT_PROPERTY_DLL
#       error Define either MLE_PROPERTY_DLL or MLE_NOT_PROPERTY_DLL as appropriate for your linkage! See propdef.h for further instructions.
#     endif /* MLE_NOT_PROPERTY_DLL */
#   endif /* ! MLE_PROPERTY_DLL */
# endif /* ! PROPERTY_EXPORTS */

/* Empty define to avoid errors when _not_ compiling an MSWindows DLL */
#ifndef PROPERTY_API
# define PROPERTY_API
#endif /* ! PROPERTY_API */

#endif /* __MLE_PROPDEF_H_ */
