/*
MIT License

Copyright (c) 2022-2026 Richard Powell

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
#include <wx/defs.h>

#include <iostream>

#if defined(WXUI_EXPECT_STL_32)
#if !defined(wxUSE_STL) || !wxUSE_STL || !wxUSE_STD_CONTAINERS || !wxUSE_STD_STRING_CONV_IN_WXSTRING
#error "Expected wxWidgets 3.2 STL and standard container/string conversions"
#endif
#elif defined(WXUI_EXPECT_STD_33)
#if !defined(wxUSE_STD_CONTAINERS) || wxUSE_STD_CONTAINERS || !wxUSE_STD_STRING_CONV_IN_WXSTRING
#error "Expected wxWidgets 3.3 non-standard containers and standard string conversions"
#endif
#elif defined(WXUI_EXPECT_UTF8)
#if !defined(wxUSE_UNICODE_UTF8) || !wxUSE_UNICODE_UTF8 || !wxUSE_UTF8_LOCALE_ONLY
#error "Expected wxWidgets UTF-8 strings and UTF-8-only locales"
#endif
#endif

int main()
{
#ifdef wxUSE_STL
    std::cout << "wxUSE_STL=" << wxUSE_STL << '\n';
#endif
    std::cout << "wxUSE_STD_CONTAINERS=" << wxUSE_STD_CONTAINERS << '\n'
              << "wxUSE_STD_STRING_CONV_IN_WXSTRING=" << wxUSE_STD_STRING_CONV_IN_WXSTRING << '\n'
              << "wxUSE_UNICODE_UTF8=" << wxUSE_UNICODE_UTF8 << '\n'
              << "wxUSE_UTF8_LOCALE_ONLY=" << wxUSE_UTF8_LOCALE_ONLY << '\n';
}
