// Copyright 2026 Code Philosophy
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

#include "IROpcodeDefs.h"

#include "transform/IRTransformer.h"

namespace hybridclr
{
namespace interp
{
namespace ir
{

ParamMetaInfo g_paramMetaInfos[] = {
    //!!!{{PARAM_META_INFOS
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 1},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int16, ParamKind::Const, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Size, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int16, ParamKind::Const, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 1},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int16, ParamKind::Const, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int16, ParamKind::Const, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Targets, 4, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::Int32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::Const, 4, 32, 1},
    {ParamCppType::UInt32, ParamKind::Const, 8, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 0},
    {ParamCppType::Int8, ParamKind::Const, 2, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Size, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Size, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::FieldOffset, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Size, 4, 16, 1},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 3},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 3},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 4},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 4},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 3},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 4},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 3},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Size, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 1},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Size, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 3},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 16, 32, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 5},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 3},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 16, 32, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 10, 16, 4},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 0},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 4},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 0},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 5},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 0},
    {ParamCppType::UInt8, ParamKind::ShortSize, 3, 8, 1},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 12, 32, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 6},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt32, ParamKind::AotInvokerIdx, 8, 32, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 0},
    {ParamCppType::UInt8, ParamKind::ShortSize, 3, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 2},
    {ParamCppType::UInt8, ParamKind::ShortSize, 2, 8, 0},
    {ParamCppType::UInt8, ParamKind::ShortSize, 3, 8, 1},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 2},
    {ParamCppType::Int32, ParamKind::Target, 4, 32, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt8, ParamKind::Const, 2, 8, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 8, 32, 2},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 8, 32, 2},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 8, 32, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 8, 32, 2},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 8, 32, 2},
    {ParamCppType::UInt32, ParamKind::FieldOffset, 12, 32, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Stack, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::Stack, 8, 16, 3},
    {ParamCppType::UInt16, ParamKind::Stack, 10, 16, 4},
    {ParamCppType::UInt16, ParamKind::Stack, 12, 16, 5},
    {ParamCppType::UInt16, ParamKind::Stack, 14, 16, 6},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},
    {ParamCppType::UInt16, ParamKind::ResolvedData, 2, 16, 0},
    {ParamCppType::UInt16, ParamKind::Stack, 4, 16, 1},
    {ParamCppType::UInt16, ParamKind::Size, 6, 16, 2},

    //!!!}}PARAM_META_INFOS
};

InstructionMetaInfo g_instructionMetaInfos[] = {
    //!!!{{INSTRUCTION_META_INFOS
    {0, 2, sizeof(LdLocI4), 0, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {2, 2, sizeof(LdLocI8), 1, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {4, 1, sizeof(LdNull), 2, InstructionFlags::None, InstructionKind::Other},
    {5, 2, sizeof(LdcI4I1), 3, InstructionFlags::None, InstructionKind::LoadConstantBits},
    {7, 2, sizeof(LdcI4I2), 4, InstructionFlags::None, InstructionKind::LoadConstantBits},
    {9, 2, sizeof(LdcI4I4), 5, InstructionFlags::None, InstructionKind::LoadConstantBits},
    {11, 1, sizeof(Br), 6, (InstructionFlags)((uint8_t)InstructionFlags::ContainsTarget | (uint8_t)InstructionFlags::NoFallthrough), InstructionKind::Other},
    {12, 2, sizeof(BrTrueI4), 7, InstructionFlags::ContainsTarget, InstructionKind::TestBranchI4},
    {14, 2, sizeof(BrFalseI4), 8, InstructionFlags::ContainsTarget, InstructionKind::TestBranchI4},
    {16, 3, sizeof(AddI4), 9, InstructionFlags::None, InstructionKind::IntegerBinary},
    {19, 3, sizeof(SubI4), 10, InstructionFlags::None, InstructionKind::IntegerBinary},
    {22, 3, sizeof(MulI4), 11, InstructionFlags::None, InstructionKind::IntegerBinary},
    {25, 3, sizeof(LdfldI4), 12, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {28, 3, sizeof(LdfldI8), 13, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {31, 3, sizeof(StfldI4), 14, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {34, 3, sizeof(StfldRef), 15, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {37, 0, sizeof(RetVoid), 16, InstructionFlags::NoFallthrough, InstructionKind::ReturnVoid},
    {37, 1, sizeof(RetI4), 17, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {38, 1, sizeof(RetI8), 18, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {39, 2, sizeof(CallInterp_void), 19, InstructionFlags::None, InstructionKind::Other},
    {41, 3, sizeof(CallInterp_ret), 20, InstructionFlags::None, InstructionKind::Other},
    {44, 0, sizeof(Nop), 21, InstructionFlags::None, InstructionKind::Other},
    {44, 1, sizeof(InitLocals1), 22, InstructionFlags::None, InstructionKind::Other},
    {45, 1, sizeof(InitLocals2), 23, InstructionFlags::None, InstructionKind::Other},
    {46, 1, sizeof(InitLocals3), 24, InstructionFlags::None, InstructionKind::Other},
    {47, 1, sizeof(InitLocals4), 25, InstructionFlags::None, InstructionKind::Other},
    {48, 2, sizeof(InitLocals), 26, InstructionFlags::None, InstructionKind::Other},
    {50, 1, sizeof(Arglist), 27, InstructionFlags::None, InstructionKind::Other},
    {51, 2, sizeof(LdLocI1), 28, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {53, 2, sizeof(LdLocU1), 29, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {55, 2, sizeof(LdLocI2), 30, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {57, 2, sizeof(LdLocU2), 31, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {59, 2, sizeof(LdLoc16), 32, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {61, 2, sizeof(LdLoc24), 33, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {63, 2, sizeof(LdLoc32), 34, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {65, 3, sizeof(LdLocAny), 35, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {68, 2, sizeof(LdLoca), 36, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {70, 2, sizeof(StLocI1), 37, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {72, 2, sizeof(StLocI2), 38, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {74, 2, sizeof(StLocI4), 39, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {76, 2, sizeof(StLocI8), 40, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {78, 2, sizeof(StLoc16), 41, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {80, 2, sizeof(StLoc24), 42, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {82, 2, sizeof(StLoc32), 43, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {84, 3, sizeof(StLocAny), 44, InstructionFlags::WritesFrameArg1, InstructionKind::StackCopy},
    {87, 2, sizeof(LdcI8I1), 45, InstructionFlags::None, InstructionKind::LoadConstantBits},
    {89, 2, sizeof(LdcI8I2), 46, InstructionFlags::None, InstructionKind::LoadConstantBits},
    {91, 2, sizeof(LdcI8I4), 47, InstructionFlags::None, InstructionKind::LoadConstantBits},
    {93, 3, sizeof(LdcI8I8), 48, InstructionFlags::None, InstructionKind::LoadConstantBits},
    {96, 2, sizeof(StcI4), 49, InstructionFlags::None, InstructionKind::Other},
    {98, 3, sizeof(StcI8), 50, InstructionFlags::None, InstructionKind::Other},
    {101, 2, sizeof(StcI4I1), 51, InstructionFlags::None, InstructionKind::Other},
    {103, 2, sizeof(StcI4I2), 52, InstructionFlags::None, InstructionKind::Other},
    {105, 2, sizeof(StcI8I1), 53, InstructionFlags::None, InstructionKind::Other},
    {107, 2, sizeof(StcI8I2), 54, InstructionFlags::None, InstructionKind::Other},
    {109, 2, sizeof(LdStr), 55, InstructionFlags::None, InstructionKind::Other},
    {111, 2, sizeof(BrTrueI8), 56, InstructionFlags::ContainsTarget, InstructionKind::TestBranchI8},
    {113, 2, sizeof(BrFalseI8), 57, InstructionFlags::ContainsTarget, InstructionKind::TestBranchI8},
    {115, 3, sizeof(BeqI4), 58, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {118, 3, sizeof(BeqI8), 59, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {121, 3, sizeof(BeqR4), 60, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {124, 3, sizeof(BeqR8), 61, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {127, 3, sizeof(BgeI4), 62, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {130, 3, sizeof(BgeI8), 63, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {133, 3, sizeof(BgeR4), 64, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {136, 3, sizeof(BgeR8), 65, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {139, 3, sizeof(BgtI4), 66, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {142, 3, sizeof(BgtI8), 67, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {145, 3, sizeof(BgtR4), 68, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {148, 3, sizeof(BgtR8), 69, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {151, 3, sizeof(BleI4), 70, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {154, 3, sizeof(BleI8), 71, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {157, 3, sizeof(BleR4), 72, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {160, 3, sizeof(BleR8), 73, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {163, 3, sizeof(BltI4), 74, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {166, 3, sizeof(BltI8), 75, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {169, 3, sizeof(BltR4), 76, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {172, 3, sizeof(BltR8), 77, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {175, 3, sizeof(BneUnI4), 78, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {178, 3, sizeof(BneUnI8), 79, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {181, 3, sizeof(BneUnR4), 80, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {184, 3, sizeof(BneUnR8), 81, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {187, 3, sizeof(BgeUnI4), 82, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {190, 3, sizeof(BgeUnI8), 83, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {193, 3, sizeof(BgeUnR4), 84, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {196, 3, sizeof(BgeUnR8), 85, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {199, 3, sizeof(BgtUnI4), 86, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {202, 3, sizeof(BgtUnI8), 87, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {205, 3, sizeof(BgtUnR4), 88, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {208, 3, sizeof(BgtUnR8), 89, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {211, 3, sizeof(BleUnI4), 90, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {214, 3, sizeof(BleUnI8), 91, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {217, 3, sizeof(BleUnR4), 92, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {220, 3, sizeof(BleUnR8), 93, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {223, 3, sizeof(BltUnI4), 94, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {226, 3, sizeof(BltUnI8), 95, InstructionFlags::ContainsTarget, InstructionKind::IntegerCompareBranch},
    {229, 3, sizeof(BltUnR4), 96, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {232, 3, sizeof(BltUnR8), 97, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {235, 2, sizeof(Switch), 98, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {237, 2, sizeof(LdIndI1), 99, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {239, 2, sizeof(LdIndU1), 100, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {241, 2, sizeof(LdIndI2), 101, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {243, 2, sizeof(LdIndI2Unaligned), 102, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {245, 2, sizeof(LdIndU2), 103, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {247, 2, sizeof(LdIndU2Unaligned), 104, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {249, 2, sizeof(LdIndI4), 105, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {251, 2, sizeof(LdIndI4Unaligned), 106, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {253, 2, sizeof(LdIndI8), 107, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {255, 2, sizeof(LdIndI8Unaligned), 108, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {257, 2, sizeof(StIndI1), 109, InstructionFlags::None, InstructionKind::Other},
    {259, 2, sizeof(StIndI2), 110, InstructionFlags::None, InstructionKind::Other},
    {261, 2, sizeof(StIndI2Unaligned), 111, InstructionFlags::None, InstructionKind::Other},
    {263, 2, sizeof(StIndI4), 112, InstructionFlags::None, InstructionKind::Other},
    {265, 2, sizeof(StIndI4Unaligned), 113, InstructionFlags::None, InstructionKind::Other},
    {267, 2, sizeof(StIndI8), 114, InstructionFlags::None, InstructionKind::Other},
    {269, 2, sizeof(StIndI8Unaligned), 115, InstructionFlags::None, InstructionKind::Other},
    {271, 2, sizeof(StIndI8I4), 116, InstructionFlags::None, InstructionKind::Other},
    {273, 2, sizeof(StIndI8I4Unaligned), 117, InstructionFlags::None, InstructionKind::Other},
    {275, 2, sizeof(StIndI8U4), 118, InstructionFlags::None, InstructionKind::Other},
    {277, 2, sizeof(StIndI8U4Unaligned), 119, InstructionFlags::None, InstructionKind::Other},
    {279, 2, sizeof(StIndRef), 120, InstructionFlags::None, InstructionKind::Other},
    {281, 3, sizeof(AddI8), 121, InstructionFlags::None, InstructionKind::IntegerBinary},
    {284, 3, sizeof(AddR4), 122, InstructionFlags::None, InstructionKind::Other},
    {287, 3, sizeof(AddR8), 123, InstructionFlags::None, InstructionKind::Other},
    {290, 3, sizeof(SubI8), 124, InstructionFlags::None, InstructionKind::IntegerBinary},
    {293, 3, sizeof(SubR4), 125, InstructionFlags::None, InstructionKind::Other},
    {296, 3, sizeof(SubR8), 126, InstructionFlags::None, InstructionKind::Other},
    {299, 3, sizeof(MulI8), 127, InstructionFlags::None, InstructionKind::IntegerBinary},
    {302, 3, sizeof(MulR4), 128, InstructionFlags::None, InstructionKind::Other},
    {305, 3, sizeof(MulR8), 129, InstructionFlags::None, InstructionKind::Other},
    {308, 3, sizeof(DivI4), 130, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {311, 3, sizeof(DivI8), 131, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {314, 3, sizeof(DivR4), 132, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {317, 3, sizeof(DivR8), 133, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {320, 3, sizeof(DivUnI4), 134, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {323, 3, sizeof(DivUnI8), 135, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {326, 3, sizeof(RemI4), 136, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {329, 3, sizeof(RemI8), 137, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {332, 3, sizeof(RemR4), 138, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {335, 3, sizeof(RemR8), 139, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {338, 3, sizeof(RemUnI4), 140, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {341, 3, sizeof(RemUnI8), 141, InstructionFlags::WritesFrameArg2, InstructionKind::IntegerBinary},
    {344, 3, sizeof(AndI4), 142, InstructionFlags::None, InstructionKind::IntegerBinary},
    {347, 3, sizeof(AndI8), 143, InstructionFlags::None, InstructionKind::IntegerBinary},
    {350, 3, sizeof(OrI4), 144, InstructionFlags::None, InstructionKind::IntegerBinary},
    {353, 3, sizeof(OrI8), 145, InstructionFlags::None, InstructionKind::IntegerBinary},
    {356, 3, sizeof(XorI4), 146, InstructionFlags::None, InstructionKind::IntegerBinary},
    {359, 3, sizeof(XorI8), 147, InstructionFlags::None, InstructionKind::IntegerBinary},
    {362, 3, sizeof(ShlI4), 148, InstructionFlags::None, InstructionKind::IntegerBinary},
    {365, 3, sizeof(ShlI8), 149, InstructionFlags::None, InstructionKind::IntegerBinary},
    {368, 3, sizeof(ShrI4), 150, InstructionFlags::None, InstructionKind::IntegerBinary},
    {371, 3, sizeof(ShrI8), 151, InstructionFlags::None, InstructionKind::IntegerBinary},
    {374, 3, sizeof(ShrUnI4), 152, InstructionFlags::None, InstructionKind::IntegerBinary},
    {377, 3, sizeof(ShrUnI8), 153, InstructionFlags::None, InstructionKind::IntegerBinary},
    {380, 3, sizeof(AddI4Imm), 154, InstructionFlags::None, InstructionKind::Other},
    {383, 4, sizeof(AddI8Imm), 155, InstructionFlags::None, InstructionKind::Other},
    {387, 3, sizeof(AddR4Imm), 156, InstructionFlags::None, InstructionKind::Other},
    {390, 4, sizeof(AddR8Imm), 157, InstructionFlags::None, InstructionKind::Other},
    {394, 3, sizeof(SubI4Imm), 158, InstructionFlags::None, InstructionKind::Other},
    {397, 4, sizeof(SubI8Imm), 159, InstructionFlags::None, InstructionKind::Other},
    {401, 3, sizeof(SubR4Imm), 160, InstructionFlags::None, InstructionKind::Other},
    {404, 4, sizeof(SubR8Imm), 161, InstructionFlags::None, InstructionKind::Other},
    {408, 3, sizeof(MulI4Imm), 162, InstructionFlags::None, InstructionKind::Other},
    {411, 4, sizeof(MulI8Imm), 163, InstructionFlags::None, InstructionKind::Other},
    {415, 3, sizeof(MulR4Imm), 164, InstructionFlags::None, InstructionKind::Other},
    {418, 4, sizeof(MulR8Imm), 165, InstructionFlags::None, InstructionKind::Other},
    {422, 3, sizeof(DivI4Imm), 166, InstructionFlags::None, InstructionKind::Other},
    {425, 4, sizeof(DivI8Imm), 167, InstructionFlags::None, InstructionKind::Other},
    {429, 3, sizeof(DivR4Imm), 168, InstructionFlags::None, InstructionKind::Other},
    {432, 4, sizeof(DivR8Imm), 169, InstructionFlags::None, InstructionKind::Other},
    {436, 3, sizeof(RemI4Imm), 170, InstructionFlags::None, InstructionKind::Other},
    {439, 4, sizeof(RemI8Imm), 171, InstructionFlags::None, InstructionKind::Other},
    {443, 3, sizeof(RemR4Imm), 172, InstructionFlags::None, InstructionKind::Other},
    {446, 4, sizeof(RemR8Imm), 173, InstructionFlags::None, InstructionKind::Other},
    {450, 3, sizeof(DivUnI4Imm), 174, InstructionFlags::None, InstructionKind::Other},
    {453, 4, sizeof(DivUnI8Imm), 175, InstructionFlags::None, InstructionKind::Other},
    {457, 3, sizeof(RemUnI4Imm), 176, InstructionFlags::None, InstructionKind::Other},
    {460, 4, sizeof(RemUnI8Imm), 177, InstructionFlags::None, InstructionKind::Other},
    {464, 3, sizeof(AndI4Imm), 178, InstructionFlags::None, InstructionKind::Other},
    {467, 4, sizeof(AndI8Imm), 179, InstructionFlags::None, InstructionKind::Other},
    {471, 3, sizeof(OrI4Imm), 180, InstructionFlags::None, InstructionKind::Other},
    {474, 4, sizeof(OrI8Imm), 181, InstructionFlags::None, InstructionKind::Other},
    {478, 3, sizeof(XorI4Imm), 182, InstructionFlags::None, InstructionKind::Other},
    {481, 4, sizeof(XorI8Imm), 183, InstructionFlags::None, InstructionKind::Other},
    {485, 3, sizeof(AddI4ImmI1), 184, InstructionFlags::None, InstructionKind::Other},
    {488, 3, sizeof(SubI4ImmI1), 185, InstructionFlags::None, InstructionKind::Other},
    {491, 3, sizeof(MulI4ImmI1), 186, InstructionFlags::None, InstructionKind::Other},
    {494, 3, sizeof(DivI4ImmI1), 187, InstructionFlags::None, InstructionKind::Other},
    {497, 3, sizeof(RemI4ImmI1), 188, InstructionFlags::None, InstructionKind::Other},
    {500, 3, sizeof(DivUnI4ImmI1), 189, InstructionFlags::None, InstructionKind::Other},
    {503, 3, sizeof(RemUnI4ImmI1), 190, InstructionFlags::None, InstructionKind::Other},
    {506, 3, sizeof(AndI4ImmI1), 191, InstructionFlags::None, InstructionKind::Other},
    {509, 3, sizeof(OrI4ImmI1), 192, InstructionFlags::None, InstructionKind::Other},
    {512, 3, sizeof(XorI4ImmI1), 193, InstructionFlags::None, InstructionKind::Other},
    {515, 3, sizeof(ShlI4ImmI1), 194, InstructionFlags::None, InstructionKind::Other},
    {518, 3, sizeof(ShrI4ImmI1), 195, InstructionFlags::None, InstructionKind::Other},
    {521, 3, sizeof(ShrUnI4ImmI1), 196, InstructionFlags::None, InstructionKind::Other},
    {524, 3, sizeof(AddI8ImmI1), 197, InstructionFlags::None, InstructionKind::Other},
    {527, 3, sizeof(SubI8ImmI1), 198, InstructionFlags::None, InstructionKind::Other},
    {530, 3, sizeof(MulI8ImmI1), 199, InstructionFlags::None, InstructionKind::Other},
    {533, 3, sizeof(DivI8ImmI1), 200, InstructionFlags::None, InstructionKind::Other},
    {536, 3, sizeof(RemI8ImmI1), 201, InstructionFlags::None, InstructionKind::Other},
    {539, 3, sizeof(DivUnI8ImmI1), 202, InstructionFlags::None, InstructionKind::Other},
    {542, 3, sizeof(RemUnI8ImmI1), 203, InstructionFlags::None, InstructionKind::Other},
    {545, 3, sizeof(AndI8ImmI1), 204, InstructionFlags::None, InstructionKind::Other},
    {548, 3, sizeof(OrI8ImmI1), 205, InstructionFlags::None, InstructionKind::Other},
    {551, 3, sizeof(XorI8ImmI1), 206, InstructionFlags::None, InstructionKind::Other},
    {554, 3, sizeof(ShlI8ImmI1), 207, InstructionFlags::None, InstructionKind::Other},
    {557, 3, sizeof(ShrI8ImmI1), 208, InstructionFlags::None, InstructionKind::Other},
    {560, 3, sizeof(ShrUnI8ImmI1), 209, InstructionFlags::None, InstructionKind::Other},
    {563, 3, sizeof(BeqI4Imm), 210, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {566, 3, sizeof(BeqI4ImmI1), 211, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {569, 3, sizeof(BneUnI4Imm), 212, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {572, 3, sizeof(BneUnI4ImmI1), 213, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {575, 3, sizeof(BgeI4Imm), 214, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {578, 3, sizeof(BgeI4ImmI1), 215, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {581, 3, sizeof(BgtI4Imm), 216, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {584, 3, sizeof(BgtI4ImmI1), 217, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {587, 3, sizeof(BleI4Imm), 218, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {590, 3, sizeof(BleI4ImmI1), 219, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {593, 3, sizeof(BltI4Imm), 220, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {596, 3, sizeof(BltI4ImmI1), 221, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {599, 3, sizeof(BgeUnI4Imm), 222, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {602, 3, sizeof(BgeUnI4ImmI1), 223, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {605, 3, sizeof(BgtUnI4Imm), 224, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {608, 3, sizeof(BgtUnI4ImmI1), 225, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {611, 3, sizeof(BleUnI4Imm), 226, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {614, 3, sizeof(BleUnI4ImmI1), 227, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {617, 3, sizeof(BltUnI4Imm), 228, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {620, 3, sizeof(BltUnI4ImmI1), 229, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {623, 4, sizeof(BeqI8Imm), 230, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {627, 3, sizeof(BeqI8ImmI1), 231, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {630, 4, sizeof(BneUnI8Imm), 232, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {634, 3, sizeof(BneUnI8ImmI1), 233, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {637, 4, sizeof(BgeI8Imm), 234, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {641, 3, sizeof(BgeI8ImmI1), 235, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {644, 4, sizeof(BgtI8Imm), 236, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {648, 3, sizeof(BgtI8ImmI1), 237, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {651, 4, sizeof(BleI8Imm), 238, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {655, 3, sizeof(BleI8ImmI1), 239, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {658, 4, sizeof(BltI8Imm), 240, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {662, 3, sizeof(BltI8ImmI1), 241, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {665, 4, sizeof(BgeUnI8Imm), 242, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {669, 3, sizeof(BgeUnI8ImmI1), 243, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {672, 4, sizeof(BgtUnI8Imm), 244, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {676, 3, sizeof(BgtUnI8ImmI1), 245, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {679, 4, sizeof(BleUnI8Imm), 246, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {683, 3, sizeof(BleUnI8ImmI1), 247, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {686, 4, sizeof(BltUnI8Imm), 248, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {690, 3, sizeof(BltUnI8ImmI1), 249, InstructionFlags::ContainsTarget, InstructionKind::Other},
    {693, 2, sizeof(NegI4), 250, InstructionFlags::None, InstructionKind::Other},
    {695, 2, sizeof(NegI8), 251, InstructionFlags::None, InstructionKind::Other},
    {697, 2, sizeof(NegR4), 252, InstructionFlags::None, InstructionKind::Other},
    {699, 2, sizeof(NegR8), 253, InstructionFlags::None, InstructionKind::Other},
    {701, 2, sizeof(NotI4), 254, InstructionFlags::None, InstructionKind::Other},
    {703, 2, sizeof(NotI8), 255, InstructionFlags::None, InstructionKind::Other},
    {705, 3, sizeof(AddOvfI4), 256, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {708, 3, sizeof(AddOvfI8), 257, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {711, 3, sizeof(AddOvfUnI4), 258, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {714, 3, sizeof(AddOvfUnI8), 259, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {717, 3, sizeof(MulOvfI4), 260, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {720, 3, sizeof(MulOvfI8), 261, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {723, 3, sizeof(MulOvfUnI4), 262, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {726, 3, sizeof(MulOvfUnI8), 263, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {729, 3, sizeof(SubOvfI4), 264, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {732, 3, sizeof(SubOvfI8), 265, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {735, 3, sizeof(SubOvfUnI4), 266, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {738, 3, sizeof(SubOvfUnI8), 267, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {741, 2, sizeof(ConvI1I4), 268, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {743, 2, sizeof(ConvI1I8), 269, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {745, 2, sizeof(ConvI1R4), 270, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {747, 2, sizeof(ConvI1R8), 271, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {749, 2, sizeof(ConvU1I4), 272, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {751, 2, sizeof(ConvU1I8), 273, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {753, 2, sizeof(ConvU1R4), 274, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {755, 2, sizeof(ConvU1R8), 275, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {757, 2, sizeof(ConvI2I4), 276, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {759, 2, sizeof(ConvI2I8), 277, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {761, 2, sizeof(ConvI2R4), 278, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {763, 2, sizeof(ConvI2R8), 279, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {765, 2, sizeof(ConvU2I4), 280, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {767, 2, sizeof(ConvU2I8), 281, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {769, 2, sizeof(ConvU2R4), 282, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {771, 2, sizeof(ConvU2R8), 283, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {773, 2, sizeof(ConvI4I8), 284, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {775, 2, sizeof(ConvI4R4), 285, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {777, 2, sizeof(ConvI4R8), 286, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {779, 2, sizeof(ConvU4I8), 287, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {781, 2, sizeof(ConvU4R4), 288, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {783, 2, sizeof(ConvU4R8), 289, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {785, 2, sizeof(ConvI8I4), 290, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {787, 2, sizeof(ConvI8U4), 291, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {789, 2, sizeof(ConvI8R4), 292, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {791, 2, sizeof(ConvI8R8), 293, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {793, 2, sizeof(ConvU8I4), 294, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {795, 2, sizeof(ConvU8R4), 295, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {797, 2, sizeof(ConvU8R8), 296, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {799, 2, sizeof(ConvR4I4), 297, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {801, 2, sizeof(ConvR4I8), 298, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {803, 2, sizeof(ConvR4R8), 299, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {805, 2, sizeof(ConvR8I4), 300, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {807, 2, sizeof(ConvR8I8), 301, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {809, 2, sizeof(ConvR8R4), 302, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {811, 2, sizeof(ConvOvfI1I4), 303, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {813, 2, sizeof(ConvOvfI1I8), 304, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {815, 2, sizeof(ConvOvfI1R4), 305, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {817, 2, sizeof(ConvOvfI1R8), 306, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {819, 2, sizeof(ConvOvfU1I4), 307, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {821, 2, sizeof(ConvOvfU1I8), 308, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {823, 2, sizeof(ConvOvfU1R4), 309, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {825, 2, sizeof(ConvOvfU1R8), 310, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {827, 2, sizeof(ConvOvfI2I4), 311, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {829, 2, sizeof(ConvOvfI2I8), 312, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {831, 2, sizeof(ConvOvfI2R4), 313, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {833, 2, sizeof(ConvOvfI2R8), 314, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {835, 2, sizeof(ConvOvfU2I4), 315, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {837, 2, sizeof(ConvOvfU2I8), 316, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {839, 2, sizeof(ConvOvfU2R4), 317, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {841, 2, sizeof(ConvOvfU2R8), 318, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {843, 2, sizeof(ConvOvfI4I8), 319, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {845, 2, sizeof(ConvOvfI4R4), 320, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {847, 2, sizeof(ConvOvfI4R8), 321, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {849, 2, sizeof(ConvOvfU4I4), 322, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {851, 2, sizeof(ConvOvfU4I8), 323, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {853, 2, sizeof(ConvOvfU4R4), 324, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {855, 2, sizeof(ConvOvfU4R8), 325, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {857, 2, sizeof(ConvOvfI8R4), 326, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {859, 2, sizeof(ConvOvfI8R8), 327, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {861, 2, sizeof(ConvOvfU8I4), 328, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {863, 2, sizeof(ConvOvfU8I8), 329, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {865, 2, sizeof(ConvOvfU8R4), 330, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {867, 2, sizeof(ConvOvfU8R8), 331, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {869, 2, sizeof(ConvOvfI1UnI4), 332, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {871, 2, sizeof(ConvOvfI1UnI8), 333, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {873, 2, sizeof(ConvOvfI1UnR4), 334, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {875, 2, sizeof(ConvOvfI1UnR8), 335, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {877, 2, sizeof(ConvOvfU1UnI4), 336, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {879, 2, sizeof(ConvOvfU1UnI8), 337, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {881, 2, sizeof(ConvOvfU1UnR4), 338, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {883, 2, sizeof(ConvOvfU1UnR8), 339, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {885, 2, sizeof(ConvOvfI2UnI4), 340, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {887, 2, sizeof(ConvOvfI2UnI8), 341, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {889, 2, sizeof(ConvOvfI2UnR4), 342, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {891, 2, sizeof(ConvOvfI2UnR8), 343, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {893, 2, sizeof(ConvOvfU2UnI4), 344, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {895, 2, sizeof(ConvOvfU2UnI8), 345, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {897, 2, sizeof(ConvOvfU2UnR4), 346, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {899, 2, sizeof(ConvOvfU2UnR8), 347, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {901, 2, sizeof(ConvOvfI4UnI4), 348, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {903, 2, sizeof(ConvOvfI4UnI8), 349, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {905, 2, sizeof(ConvOvfI4UnR4), 350, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {907, 2, sizeof(ConvOvfI4UnR8), 351, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {909, 2, sizeof(ConvOvfU4UnI8), 352, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {911, 2, sizeof(ConvOvfU4UnR4), 353, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {913, 2, sizeof(ConvOvfU4UnR8), 354, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {915, 2, sizeof(ConvOvfI8UnI8), 355, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {917, 2, sizeof(ConvOvfI8UnR4), 356, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {919, 2, sizeof(ConvOvfI8UnR8), 357, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {921, 2, sizeof(ConvOvfU8UnR4), 358, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {923, 2, sizeof(ConvOvfU8UnR8), 359, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {925, 3, sizeof(CeqI4), 360, InstructionFlags::None, InstructionKind::IntegerCompare},
    {928, 3, sizeof(CeqI8), 361, InstructionFlags::None, InstructionKind::IntegerCompare},
    {931, 3, sizeof(CeqR4), 362, InstructionFlags::None, InstructionKind::Other},
    {934, 3, sizeof(CeqR8), 363, InstructionFlags::None, InstructionKind::Other},
    {937, 3, sizeof(CgtI4), 364, InstructionFlags::None, InstructionKind::IntegerCompare},
    {940, 3, sizeof(CgtI8), 365, InstructionFlags::None, InstructionKind::IntegerCompare},
    {943, 3, sizeof(CgtR4), 366, InstructionFlags::None, InstructionKind::Other},
    {946, 3, sizeof(CgtR8), 367, InstructionFlags::None, InstructionKind::Other},
    {949, 3, sizeof(CgtUnI4), 368, InstructionFlags::None, InstructionKind::IntegerCompare},
    {952, 3, sizeof(CgtUnI8), 369, InstructionFlags::None, InstructionKind::IntegerCompare},
    {955, 3, sizeof(CgtUnR4), 370, InstructionFlags::None, InstructionKind::Other},
    {958, 3, sizeof(CgtUnR8), 371, InstructionFlags::None, InstructionKind::Other},
    {961, 3, sizeof(CltI4), 372, InstructionFlags::None, InstructionKind::IntegerCompare},
    {964, 3, sizeof(CltI8), 373, InstructionFlags::None, InstructionKind::IntegerCompare},
    {967, 3, sizeof(CltR4), 374, InstructionFlags::None, InstructionKind::Other},
    {970, 3, sizeof(CltR8), 375, InstructionFlags::None, InstructionKind::Other},
    {973, 3, sizeof(CltUnI4), 376, InstructionFlags::None, InstructionKind::IntegerCompare},
    {976, 3, sizeof(CltUnI8), 377, InstructionFlags::None, InstructionKind::IntegerCompare},
    {979, 3, sizeof(CltUnR4), 378, InstructionFlags::None, InstructionKind::Other},
    {982, 3, sizeof(CltUnR8), 379, InstructionFlags::None, InstructionKind::Other},
    {985, 1, sizeof(InitObjI1), 380, InstructionFlags::None, InstructionKind::Other},
    {986, 1, sizeof(InitObjI2), 381, InstructionFlags::None, InstructionKind::Other},
    {987, 1, sizeof(InitObjI2Unaligned), 382, InstructionFlags::None, InstructionKind::Other},
    {988, 1, sizeof(InitObjI4), 383, InstructionFlags::None, InstructionKind::Other},
    {989, 1, sizeof(InitObjI4Unaligned), 384, InstructionFlags::None, InstructionKind::Other},
    {990, 1, sizeof(InitObjI8), 385, InstructionFlags::None, InstructionKind::Other},
    {991, 1, sizeof(InitObjI8Unaligned), 386, InstructionFlags::None, InstructionKind::Other},
    {992, 1, sizeof(InitObj12), 387, InstructionFlags::None, InstructionKind::Other},
    {993, 1, sizeof(InitObj16), 388, InstructionFlags::None, InstructionKind::Other},
    {994, 1, sizeof(InitObj20), 389, InstructionFlags::None, InstructionKind::Other},
    {995, 1, sizeof(InitObj24), 390, InstructionFlags::None, InstructionKind::Other},
    {996, 1, sizeof(InitObjRef), 391, InstructionFlags::None, InstructionKind::Other},
    {997, 2, sizeof(InitObjAny), 392, InstructionFlags::None, InstructionKind::Other},
    {999, 2, sizeof(InitObjAnyRef), 393, InstructionFlags::None, InstructionKind::Other},
    {1001, 2, sizeof(CpObjI1), 394, InstructionFlags::None, InstructionKind::Other},
    {1003, 2, sizeof(CpObjI2), 395, InstructionFlags::None, InstructionKind::Other},
    {1005, 2, sizeof(CpObjI4), 396, InstructionFlags::None, InstructionKind::Other},
    {1007, 2, sizeof(CpObjI8), 397, InstructionFlags::None, InstructionKind::Other},
    {1009, 2, sizeof(CpObj12), 398, InstructionFlags::None, InstructionKind::Other},
    {1011, 2, sizeof(CpObj16), 399, InstructionFlags::None, InstructionKind::Other},
    {1013, 2, sizeof(CpObj20), 400, InstructionFlags::None, InstructionKind::Other},
    {1015, 2, sizeof(CpObj24), 401, InstructionFlags::None, InstructionKind::Other},
    {1017, 2, sizeof(CpObjRef), 402, InstructionFlags::None, InstructionKind::Other},
    {1019, 3, sizeof(CpObjAny), 403, InstructionFlags::None, InstructionKind::Other},
    {1022, 3, sizeof(CpObjAnyRef), 404, InstructionFlags::None, InstructionKind::Other},
    {1025, 2, sizeof(LdObjI1), 405, InstructionFlags::None, InstructionKind::Other},
    {1027, 2, sizeof(LdObjI2), 406, InstructionFlags::None, InstructionKind::Other},
    {1029, 2, sizeof(LdObjI4), 407, InstructionFlags::None, InstructionKind::Other},
    {1031, 2, sizeof(LdObjI8), 408, InstructionFlags::None, InstructionKind::Other},
    {1033, 2, sizeof(LdObj12), 409, InstructionFlags::None, InstructionKind::Other},
    {1035, 2, sizeof(LdObj16), 410, InstructionFlags::None, InstructionKind::Other},
    {1037, 2, sizeof(LdObj20), 411, InstructionFlags::None, InstructionKind::Other},
    {1039, 2, sizeof(LdObj24), 412, InstructionFlags::None, InstructionKind::Other},
    {1041, 2, sizeof(LdObjRef), 413, InstructionFlags::None, InstructionKind::Other},
    {1043, 3, sizeof(LdObjAny), 414, InstructionFlags::None, InstructionKind::Other},
    {1046, 3, sizeof(LdObjAnyRef), 415, InstructionFlags::None, InstructionKind::Other},
    {1049, 3, sizeof(StObjRef), 416, InstructionFlags::None, InstructionKind::Other},
    {1052, 3, sizeof(StObjAny), 417, InstructionFlags::None, InstructionKind::Other},
    {1055, 3, sizeof(StObjAnyRef), 418, InstructionFlags::None, InstructionKind::Other},
    {1058, 3, sizeof(CastClass), 419, InstructionFlags::None, InstructionKind::Other},
    {1061, 3, sizeof(IsInst), 420, InstructionFlags::None, InstructionKind::Other},
    {1064, 3, sizeof(Box), 421, InstructionFlags::None, InstructionKind::Other},
    {1067, 3, sizeof(Unbox), 422, InstructionFlags::None, InstructionKind::Other},
    {1070, 3, sizeof(UnboxAny), 423, InstructionFlags::None, InstructionKind::Other},
    {1073, 3, sizeof(NewArr), 424, InstructionFlags::None, InstructionKind::Other},
    {1076, 2, sizeof(LdLen), 425, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {1078, 4, sizeof(Ldelema), 426, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1082, 4, sizeof(LdelemaReadOnly), 427, InstructionFlags::None, InstructionKind::Other},
    {1086, 3, sizeof(LdelemI1), 428, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1089, 3, sizeof(LdelemU1), 429, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1092, 3, sizeof(LdelemI2), 430, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1095, 3, sizeof(LdelemU2), 431, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1098, 3, sizeof(LdelemI4), 432, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1101, 3, sizeof(LdelemI8), 433, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1104, 3, sizeof(LdelemR4), 434, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1107, 3, sizeof(LdelemR8), 435, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1110, 3, sizeof(LdelemRef), 436, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1113, 4, sizeof(LdelemRefWithCheck), 437, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1117, 4, sizeof(LdelemAny), 438, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1121, 3, sizeof(StelemI1), 439, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1124, 3, sizeof(StelemI2), 440, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1127, 3, sizeof(StelemI4), 441, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1130, 3, sizeof(StelemI8), 442, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1133, 3, sizeof(StelemR4), 443, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1136, 3, sizeof(StelemR8), 444, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1139, 3, sizeof(StelemRef), 445, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1142, 4, sizeof(StelemRefWithCheck), 446, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1146, 4, sizeof(StelemAny), 447, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1150, 4, sizeof(StelemAnyRef), 448, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1154, 4, sizeof(LdelemaIndexI8), 449, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1158, 4, sizeof(LdelemaReadOnlyIndexI8), 450, InstructionFlags::None, InstructionKind::Other},
    {1162, 3, sizeof(LdelemI1IndexI8), 451, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1165, 3, sizeof(LdelemU1IndexI8), 452, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1168, 3, sizeof(LdelemI2IndexI8), 453, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1171, 3, sizeof(LdelemU2IndexI8), 454, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1174, 3, sizeof(LdelemI4IndexI8), 455, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1177, 3, sizeof(LdelemI8IndexI8), 456, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1180, 3, sizeof(LdelemR4IndexI8), 457, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1183, 3, sizeof(LdelemR8IndexI8), 458, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1186, 3, sizeof(LdelemRefIndexI8), 459, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1189, 4, sizeof(LdelemRefWithCheckIndexI8), 460, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1193, 4, sizeof(LdelemAnyIndexI8), 461, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1197, 3, sizeof(StelemI1IndexI8), 462, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1200, 3, sizeof(StelemI2IndexI8), 463, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1203, 3, sizeof(StelemI4IndexI8), 464, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1206, 3, sizeof(StelemI8IndexI8), 465, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1209, 3, sizeof(StelemR4IndexI8), 466, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1212, 3, sizeof(StelemR8IndexI8), 467, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1215, 3, sizeof(StelemRefIndexI8), 468, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1218, 4, sizeof(StelemRefWithCheckIndexI8), 469, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1222, 4, sizeof(StelemAnyIndexI8), 470, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1226, 4, sizeof(StelemAnyRefIndexI8), 471, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1230, 3, sizeof(MkRefAny), 472, InstructionFlags::None, InstructionKind::Other},
    {1233, 3, sizeof(RefAnyVal), 473, InstructionFlags::None, InstructionKind::Other},
    {1236, 2, sizeof(RefAnyType), 474, InstructionFlags::None, InstructionKind::Other},
    {1238, 2, sizeof(LdToken), 475, InstructionFlags::None, InstructionKind::Other},
    {1240, 1, sizeof(CkfiniteR4), 476, InstructionFlags::None, InstructionKind::Other},
    {1241, 1, sizeof(CkfiniteR8), 477, InstructionFlags::None, InstructionKind::Other},
    {1242, 2, sizeof(LocAllocU4), 478, InstructionFlags::None, InstructionKind::Other},
    {1244, 2, sizeof(LocAllocU8), 479, InstructionFlags::None, InstructionKind::Other},
    {1246, 3, sizeof(InitBlk), 480, InstructionFlags::None, InstructionKind::Other},
    {1249, 3, sizeof(CpBlk), 481, InstructionFlags::None, InstructionKind::Other},
    {1252, 0, sizeof(MemoryBarrier), 482, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1252, 2, sizeof(Ldftn), 483, InstructionFlags::None, InstructionKind::Other},
    {1254, 3, sizeof(Ldvirtftn), 484, InstructionFlags::None, InstructionKind::Other},
    {1257, 3, sizeof(LdfldI1), 485, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1260, 3, sizeof(LdfldU1), 486, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1263, 3, sizeof(LdfldI2), 487, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1266, 3, sizeof(LdfldI2Unaligned), 488, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1269, 3, sizeof(LdfldU2), 489, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1272, 3, sizeof(LdfldU2Unaligned), 490, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1275, 3, sizeof(Ldfld8), 491, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1278, 3, sizeof(Ldfld8Aligned), 492, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1281, 3, sizeof(Ldfld12), 493, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1284, 3, sizeof(Ldfld12Aligned), 494, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1287, 3, sizeof(Ldfld16), 495, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1290, 3, sizeof(Ldfld16Aligned), 496, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1293, 3, sizeof(Ldfld20), 497, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1296, 3, sizeof(Ldfld24), 498, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1299, 3, sizeof(Ldfld28), 499, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1302, 3, sizeof(Ldfld32), 500, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1305, 4, sizeof(LdfldAny), 501, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1309, 3, sizeof(LdvfldI1), 502, InstructionFlags::None, InstructionKind::Other},
    {1312, 3, sizeof(LdvfldU1), 503, InstructionFlags::None, InstructionKind::Other},
    {1315, 3, sizeof(LdvfldI2), 504, InstructionFlags::None, InstructionKind::Other},
    {1318, 3, sizeof(LdvfldI2Unaligned), 505, InstructionFlags::None, InstructionKind::Other},
    {1321, 3, sizeof(LdvfldU2), 506, InstructionFlags::None, InstructionKind::Other},
    {1324, 3, sizeof(LdvfldU2Unaligned), 507, InstructionFlags::None, InstructionKind::Other},
    {1327, 3, sizeof(LdvfldI4), 508, InstructionFlags::None, InstructionKind::Other},
    {1330, 3, sizeof(LdvfldI8), 509, InstructionFlags::None, InstructionKind::Other},
    {1333, 3, sizeof(Ldvfld8), 510, InstructionFlags::None, InstructionKind::Other},
    {1336, 3, sizeof(Ldvfld8Aligned), 511, InstructionFlags::None, InstructionKind::Other},
    {1339, 3, sizeof(Ldvfld12), 512, InstructionFlags::None, InstructionKind::Other},
    {1342, 3, sizeof(Ldvfld12Aligned), 513, InstructionFlags::None, InstructionKind::Other},
    {1345, 3, sizeof(Ldvfld16), 514, InstructionFlags::None, InstructionKind::Other},
    {1348, 3, sizeof(Ldvfld16Aligned), 515, InstructionFlags::None, InstructionKind::Other},
    {1351, 3, sizeof(Ldvfld20), 516, InstructionFlags::None, InstructionKind::Other},
    {1354, 3, sizeof(Ldvfld24), 517, InstructionFlags::None, InstructionKind::Other},
    {1357, 3, sizeof(Ldvfld28), 518, InstructionFlags::None, InstructionKind::Other},
    {1360, 3, sizeof(Ldvfld32), 519, InstructionFlags::None, InstructionKind::Other},
    {1363, 4, sizeof(LdvfldAny), 520, InstructionFlags::None, InstructionKind::Other},
    {1367, 3, sizeof(Ldflda), 521, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1370, 4, sizeof(LdfldRefRefI1), 522, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1374, 4, sizeof(LdfldRefRefU1), 523, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1378, 4, sizeof(LdfldRefRefI2), 524, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1382, 4, sizeof(LdfldRefRefU2), 525, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1386, 4, sizeof(LdfldRefRefI4), 526, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1390, 4, sizeof(LdfldRefRefI8), 527, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1394, 4, sizeof(LdfldRefRef12), 528, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1398, 4, sizeof(LdfldRefRef16), 529, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1402, 4, sizeof(LdfldRefRef20), 530, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1406, 4, sizeof(LdfldRefRef24), 531, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1410, 4, sizeof(LdfldRefRef28), 532, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1414, 4, sizeof(LdfldRefRef32), 533, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1418, 4, sizeof(LdfldRefLdflda), 534, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1422, 4, sizeof(LdvfldRefI1), 535, InstructionFlags::None, InstructionKind::Other},
    {1426, 4, sizeof(LdvfldRefU1), 536, InstructionFlags::None, InstructionKind::Other},
    {1430, 4, sizeof(LdvfldRefI2), 537, InstructionFlags::None, InstructionKind::Other},
    {1434, 4, sizeof(LdvfldRefU2), 538, InstructionFlags::None, InstructionKind::Other},
    {1438, 4, sizeof(LdvfldRefI4), 539, InstructionFlags::None, InstructionKind::Other},
    {1442, 4, sizeof(LdvfldRefI8), 540, InstructionFlags::None, InstructionKind::Other},
    {1446, 4, sizeof(LdvfldRef12), 541, InstructionFlags::None, InstructionKind::Other},
    {1450, 4, sizeof(LdvfldRef16), 542, InstructionFlags::None, InstructionKind::Other},
    {1454, 4, sizeof(LdvfldRef20), 543, InstructionFlags::None, InstructionKind::Other},
    {1458, 4, sizeof(LdvfldRef24), 544, InstructionFlags::None, InstructionKind::Other},
    {1462, 4, sizeof(LdvfldRef28), 545, InstructionFlags::None, InstructionKind::Other},
    {1466, 4, sizeof(LdvfldRef32), 546, InstructionFlags::None, InstructionKind::Other},
    {1470, 3, sizeof(StfldI1), 547, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1473, 3, sizeof(StfldI2), 548, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1476, 3, sizeof(StfldI2Unaligned), 549, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1479, 3, sizeof(StfldI8), 550, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1482, 3, sizeof(Stfld8), 551, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1485, 3, sizeof(Stfld8Aligned), 552, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1488, 3, sizeof(Stfld12), 553, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1491, 3, sizeof(Stfld12Aligned), 554, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1494, 3, sizeof(Stfld16), 555, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1497, 3, sizeof(Stfld16Aligned), 556, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1500, 3, sizeof(Stfld20), 557, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1503, 3, sizeof(Stfld24), 558, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1506, 3, sizeof(Stfld28), 559, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1509, 3, sizeof(Stfld32), 560, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1512, 4, sizeof(StfldAny), 561, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1516, 4, sizeof(StfldAnyRef), 562, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1520, 3, sizeof(LdsfldI1), 563, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1523, 3, sizeof(LdsfldU1), 564, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1526, 3, sizeof(LdsfldI2), 565, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1529, 3, sizeof(LdsfldU2), 566, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1532, 3, sizeof(LdsfldI4), 567, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1535, 3, sizeof(LdsfldI8), 568, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1538, 3, sizeof(Ldsfld8), 569, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1541, 3, sizeof(Ldsfld8Aligned), 570, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1544, 3, sizeof(Ldsfld12), 571, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1547, 3, sizeof(Ldsfld12Aligned), 572, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1550, 3, sizeof(Ldsfld16), 573, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1553, 3, sizeof(Ldsfld16Aligned), 574, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1556, 4, sizeof(LdsfldAny), 575, InstructionFlags::WritesFrameArg3, InstructionKind::ChecksStaticFieldClass},
    {1560, 3, sizeof(Ldsflda), 576, InstructionFlags::WritesFrameArg2, InstructionKind::ChecksStaticFieldClass},
    {1563, 2, sizeof(LdsfldRvaData), 577, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {1565, 3, sizeof(StsfldI1), 578, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1568, 3, sizeof(StsfldI2), 579, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1571, 3, sizeof(StsfldI4), 580, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1574, 3, sizeof(StsfldI8), 581, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1577, 3, sizeof(Stsfld8), 582, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1580, 3, sizeof(Stsfld8Aligned), 583, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1583, 3, sizeof(Stsfld12), 584, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1586, 3, sizeof(Stsfld12Aligned), 585, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1589, 3, sizeof(Stsfld16), 586, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1592, 3, sizeof(Stsfld16Aligned), 587, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1595, 3, sizeof(StsfldRef), 588, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1598, 4, sizeof(StsfldAny), 589, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1602, 4, sizeof(StsfldAnyRef), 590, InstructionFlags::NoFrameWrite, InstructionKind::ChecksStaticFieldClass},
    {1606, 3, sizeof(LdsfldThreadStaticI1), 591, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1609, 3, sizeof(LdsfldThreadStaticU1), 592, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1612, 3, sizeof(LdsfldThreadStaticI2), 593, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1615, 3, sizeof(LdsfldThreadStaticU2), 594, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1618, 3, sizeof(LdsfldThreadStaticI4), 595, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1621, 3, sizeof(LdsfldThreadStaticI8), 596, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1624, 4, sizeof(LdsfldThreadStaticAny), 597, InstructionFlags::WritesFrameArg3, InstructionKind::Other},
    {1628, 3, sizeof(LdsfldaThreadStatic), 598, InstructionFlags::WritesFrameArg2, InstructionKind::Other},
    {1631, 3, sizeof(StsfldThreadStaticI1), 599, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1634, 3, sizeof(StsfldThreadStaticI2), 600, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1637, 3, sizeof(StsfldThreadStaticI4), 601, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1640, 3, sizeof(StsfldThreadStaticI8), 602, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1643, 3, sizeof(StsfldThreadStaticRef), 603, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1646, 4, sizeof(StsfldThreadStaticAny), 604, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1650, 4, sizeof(StsfldThreadStaticAnyRef), 605, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {1654, 1, sizeof(RetI1), 606, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1655, 1, sizeof(RetI2), 607, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1656, 1, sizeof(Ret12), 608, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1657, 1, sizeof(Ret16), 609, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1658, 1, sizeof(Ret20), 610, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1659, 1, sizeof(Ret24), 611, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1660, 1, sizeof(Ret28), 612, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1661, 1, sizeof(Ret32), 613, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1662, 2, sizeof(RetAny), 614, InstructionFlags::NoFallthrough, InstructionKind::ReturnValue},
    {1664, 3, sizeof(CallNativeInstance_void), 615, InstructionFlags::None, InstructionKind::Other},
    {1667, 3, sizeof(CallNativeStatic_void), 616, InstructionFlags::None, InstructionKind::Other},
    {1670, 4, sizeof(CallNativeInstance_ret), 617, InstructionFlags::None, InstructionKind::Other},
    {1674, 4, sizeof(CallNativeStatic_ret), 618, InstructionFlags::None, InstructionKind::Other},
    {1678, 5, sizeof(CallNativeInstance_ret_expand), 619, InstructionFlags::None, InstructionKind::Other},
    {1683, 5, sizeof(CallNativeStatic_ret_expand), 620, InstructionFlags::None, InstructionKind::Other},
    {1688, 3, sizeof(CallVirt_void), 621, InstructionFlags::None, InstructionKind::Other},
    {1691, 4, sizeof(CallVirt_ret), 622, InstructionFlags::None, InstructionKind::Other},
    {1695, 5, sizeof(CallVirt_ret_expand), 623, InstructionFlags::None, InstructionKind::Other},
    {1700, 3, sizeof(CallVirtInterp_void), 624, InstructionFlags::None, InstructionKind::Other},
    {1703, 4, sizeof(CallVirtInterp_ret), 625, InstructionFlags::None, InstructionKind::Other},
    {1707, 5, sizeof(CallVirtInterp_ret_expand), 626, InstructionFlags::None, InstructionKind::Other},
    {1712, 2, sizeof(CallInterpVirtFast_void), 627, InstructionFlags::None, InstructionKind::Other},
    {1714, 3, sizeof(CallInterpVirtFast_ret), 628, InstructionFlags::None, InstructionKind::Other},
    {1717, 4, sizeof(CallDelegateInvoke_void), 629, InstructionFlags::None, InstructionKind::Other},
    {1721, 6, sizeof(CallDelegateInvoke_ret), 630, InstructionFlags::None, InstructionKind::Other},
    {1727, 6, sizeof(CallDelegateInvoke_ret_expand), 631, InstructionFlags::None, InstructionKind::Other},
    {1733, 3, sizeof(CallDelegateBeginInvoke), 632, InstructionFlags::None, InstructionKind::Other},
    {1736, 2, sizeof(CallDelegateEndInvoke_void), 633, InstructionFlags::None, InstructionKind::Other},
    {1738, 3, sizeof(CallDelegateEndInvoke_ret), 634, InstructionFlags::None, InstructionKind::Other},
    {1741, 3, sizeof(CallPInvoke_void), 635, InstructionFlags::None, InstructionKind::Other},
    {1744, 4, sizeof(CallPInvoke_ret), 636, InstructionFlags::None, InstructionKind::Other},
    {1748, 5, sizeof(CallPInvoke_ret_expand), 637, InstructionFlags::None, InstructionKind::Other},
    {1753, 5, sizeof(CallInd_void), 638, InstructionFlags::None, InstructionKind::Other},
    {1758, 6, sizeof(CallInd_ret), 639, InstructionFlags::None, InstructionKind::Other},
    {1764, 7, sizeof(CallInd_ret_expand), 640, InstructionFlags::None, InstructionKind::Other},
    {1771, 3, sizeof(BoxRefInplace), 641, InstructionFlags::None, InstructionKind::Other},
    {1774, 3, sizeof(NewObjInterp), 642, InstructionFlags::None, InstructionKind::Other},
    {1777, 3, sizeof(NewValueTypeInterp), 643, InstructionFlags::None, InstructionKind::Other},
    {1780, 3, sizeof(AllocObjectForCtor), 644, InstructionFlags::None, InstructionKind::Other},
    {1783, 3, sizeof(InitValueTypeForCtor), 645, InstructionFlags::None, InstructionKind::Other},
    {1786, 4, sizeof(NewObjAot), 646, InstructionFlags::None, InstructionKind::Other},
    {1790, 4, sizeof(NewValueTypeAot), 647, InstructionFlags::None, InstructionKind::Other},
    {1794, 1, sizeof(Throw), 648, InstructionFlags::NoFallthrough, InstructionKind::Other},
    {1795, 0, sizeof(Rethrow), 649, InstructionFlags::NoFallthrough, InstructionKind::Other},
    {1795, 3, sizeof(LeaveTryWithFinally), 650, (InstructionFlags)((uint8_t)InstructionFlags::ContainsTarget | (uint8_t)InstructionFlags::NoFallthrough),
     InstructionKind::Other},
    {1798, 3, sizeof(LeaveCatchWithFinally), 651, (InstructionFlags)((uint8_t)InstructionFlags::ContainsTarget | (uint8_t)InstructionFlags::NoFallthrough),
     InstructionKind::Other},
    {1801, 1, sizeof(LeaveCatchWithoutFinally), 652, (InstructionFlags)((uint8_t)InstructionFlags::ContainsTarget | (uint8_t)InstructionFlags::NoFallthrough),
     InstructionKind::Other},
    {1802, 1, sizeof(EndFilter), 653, InstructionFlags::NoFallthrough, InstructionKind::Other},
    {1803, 0, sizeof(EndFinally), 654, InstructionFlags::NoFallthrough, InstructionKind::Other},
    {1803, 0, sizeof(EndFault), 655, InstructionFlags::NoFallthrough, InstructionKind::Other},
    {1803, 4, sizeof(NewDelegateFast), 656, InstructionFlags::None, InstructionKind::Other},
    {1807, 4, sizeof(NewDelegateSlow), 657, InstructionFlags::None, InstructionKind::Other},
    {1811, 3, sizeof(CallNullableCtor), 658, InstructionFlags::None, InstructionKind::Other},
    {1814, 3, sizeof(CallNullableGetValueOrDefault), 659, InstructionFlags::None, InstructionKind::Other},
    {1817, 3, sizeof(CallNullableGetValue), 660, InstructionFlags::None, InstructionKind::Other},
    {1820, 3, sizeof(CallNullableHasValue), 661, InstructionFlags::None, InstructionKind::Other},
    {1823, 3, sizeof(CallArrayGetGenericValueImpl), 662, InstructionFlags::None, InstructionKind::Other},
    {1826, 3, sizeof(CallArraySetGenericValueImpl), 663, InstructionFlags::None, InstructionKind::Other},
    {1829, 4, sizeof(CallInterlockedCompareExchangeI4), 664, InstructionFlags::None, InstructionKind::Other},
    {1833, 4, sizeof(CallInterlockedCompareExchangeI8), 665, InstructionFlags::None, InstructionKind::Other},
    {1837, 4, sizeof(CallInterlockedCompareExchangeRef), 666, InstructionFlags::None, InstructionKind::Other},
    {1841, 3, sizeof(CallInterlockedExchangeI4), 667, InstructionFlags::None, InstructionKind::Other},
    {1844, 3, sizeof(CallInterlockedExchangeI8), 668, InstructionFlags::None, InstructionKind::Other},
    {1847, 3, sizeof(CallInterlockedExchangeRef), 669, InstructionFlags::None, InstructionKind::Other},
    {1850, 3, sizeof(CallJitHelpersUnsafeEnumCastI4), 670, InstructionFlags::None, InstructionKind::Other},
    {1853, 2, sizeof(CallJitHelpersUnsafeEnumCastI8), 671, InstructionFlags::None, InstructionKind::Other},
    {1855, 1, sizeof(CallAssemblyGetExecutingAssembly), 672, InstructionFlags::None, InstructionKind::Other},
    {1856, 1, sizeof(CallMethodBaseGetCurrentMethod), 673, InstructionFlags::None, InstructionKind::Other},
    {1857, 3, sizeof(CallUnityEngineVector2Ctor2), 674, InstructionFlags::None, InstructionKind::Other},
    {1860, 3, sizeof(CallUnityEngineVector3Ctor2), 675, InstructionFlags::None, InstructionKind::Other},
    {1863, 4, sizeof(CallUnityEngineVector3Ctor3), 676, InstructionFlags::None, InstructionKind::Other},
    {1867, 4, sizeof(CallUnityEngineVector4Ctor2), 677, InstructionFlags::None, InstructionKind::Other},
    {1871, 4, sizeof(CallUnityEngineVector4Ctor3), 678, InstructionFlags::None, InstructionKind::Other},
    {1875, 5, sizeof(CallUnityEngineVector4Ctor4), 679, InstructionFlags::None, InstructionKind::Other},
    {1880, 3, sizeof(CallActivatorCreateInstanceValueType), 680, InstructionFlags::None, InstructionKind::Other},
    {1883, 3, sizeof(CallActivatorCreateInstanceReferenceType), 681, InstructionFlags::None, InstructionKind::Other},
    {1886, 2, sizeof(CallGetEnumLongHashCode), 682, InstructionFlags::None, InstructionKind::Other},
    {1888, 2, sizeof(NewStringCharArray), 683, InstructionFlags::None, InstructionKind::Other},
    {1890, 3, sizeof(NewStringRepeatChar), 684, InstructionFlags::None, InstructionKind::Other},
    {1893, 4, sizeof(NewStringCharArrayRange), 685, InstructionFlags::None, InstructionKind::Other},
    {1897, 3, sizeof(NewNullable), 686, InstructionFlags::None, InstructionKind::Other},
    {1900, 3, sizeof(NewMdArrayLengths), 687, InstructionFlags::None, InstructionKind::Other},
    {1903, 4, sizeof(NewMdArrayLengthsBounds), 688, InstructionFlags::None, InstructionKind::Other},
    {1907, 1, sizeof(NewSystemObject), 689, InstructionFlags::None, InstructionKind::Other},
    {1908, 3, sizeof(NewVector2), 690, InstructionFlags::None, InstructionKind::Other},
    {1911, 3, sizeof(NewVector3_2), 691, InstructionFlags::None, InstructionKind::Other},
    {1914, 4, sizeof(NewVector3_3), 692, InstructionFlags::None, InstructionKind::Other},
    {1918, 3, sizeof(NewVector4_2), 693, InstructionFlags::None, InstructionKind::Other},
    {1921, 4, sizeof(NewVector4_3), 694, InstructionFlags::None, InstructionKind::Other},
    {1925, 5, sizeof(NewVector4_4), 695, InstructionFlags::None, InstructionKind::Other},
    {1930, 3, sizeof(GetMdArrayElementI1), 696, InstructionFlags::None, InstructionKind::Other},
    {1933, 3, sizeof(GetMdArrayElementU1), 697, InstructionFlags::None, InstructionKind::Other},
    {1936, 3, sizeof(GetMdArrayElementI2), 698, InstructionFlags::None, InstructionKind::Other},
    {1939, 3, sizeof(GetMdArrayElementU2), 699, InstructionFlags::None, InstructionKind::Other},
    {1942, 3, sizeof(GetMdArrayElementI4), 700, InstructionFlags::None, InstructionKind::Other},
    {1945, 3, sizeof(GetMdArrayElementI8), 701, InstructionFlags::None, InstructionKind::Other},
    {1948, 3, sizeof(GetMdArrayElementN), 702, InstructionFlags::None, InstructionKind::Other},
    {1951, 3, sizeof(GetMdArrayElementAddress), 703, InstructionFlags::None, InstructionKind::Other},
    {1954, 3, sizeof(SetMdArrayElementI1), 704, InstructionFlags::None, InstructionKind::Other},
    {1957, 3, sizeof(SetMdArrayElementU1), 705, InstructionFlags::None, InstructionKind::Other},
    {1960, 3, sizeof(SetMdArrayElementI2), 706, InstructionFlags::None, InstructionKind::Other},
    {1963, 3, sizeof(SetMdArrayElementU2), 707, InstructionFlags::None, InstructionKind::Other},
    {1966, 3, sizeof(SetMdArrayElementI4), 708, InstructionFlags::None, InstructionKind::Other},
    {1969, 3, sizeof(SetMdArrayElementI8), 709, InstructionFlags::None, InstructionKind::Other},
    {1972, 3, sizeof(SetMdArrayElementRef), 710, InstructionFlags::None, InstructionKind::Other},
    {1975, 3, sizeof(SetMdArrayElementN), 711, InstructionFlags::None, InstructionKind::Other},
    {1978, 3, sizeof(SetMdArrayElementWriteBarrierN), 712, InstructionFlags::None, InstructionKind::Other},
    {1981, 4, sizeof(LdfldAny_L), 713, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1985, 4, sizeof(LdvfldAny_L), 714, InstructionFlags::None, InstructionKind::Other},
    {1989, 3, sizeof(Ldflda_L), 715, InstructionFlags::WritesFrameArg1, InstructionKind::ChecksFieldReceiver},
    {1992, 3, sizeof(StfldRef_L), 716, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1995, 4, sizeof(StfldAny_L), 717, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {1999, 4, sizeof(StfldAnyRef_L), 718, InstructionFlags::None, InstructionKind::ChecksFieldReceiver},
    {2003, 1, sizeof(CallGeneralStatic_v_0), 719, InstructionFlags::None, InstructionKind::Other},
    {2004, 2, sizeof(CallGeneralStatic_i1_0), 720, InstructionFlags::None, InstructionKind::Other},
    {2006, 2, sizeof(CallGeneralStatic_u1_0), 721, InstructionFlags::None, InstructionKind::Other},
    {2008, 2, sizeof(CallGeneralStatic_i2_0), 722, InstructionFlags::None, InstructionKind::Other},
    {2010, 2, sizeof(CallGeneralStatic_u2_0), 723, InstructionFlags::None, InstructionKind::Other},
    {2012, 2, sizeof(CallGeneralStatic_i4_0), 724, InstructionFlags::None, InstructionKind::Other},
    {2014, 2, sizeof(CallGeneralStatic_i8_0), 725, InstructionFlags::None, InstructionKind::Other},
    {2016, 2, sizeof(CallGeneralStatic_f4_0), 726, InstructionFlags::None, InstructionKind::Other},
    {2018, 2, sizeof(CallGeneralStatic_f8_0), 727, InstructionFlags::None, InstructionKind::Other},
    {2020, 2, sizeof(CallGeneralStatic_v_i1_1), 728, InstructionFlags::None, InstructionKind::Other},
    {2022, 3, sizeof(CallGeneralStatic_i1_i1_1), 729, InstructionFlags::None, InstructionKind::Other},
    {2025, 3, sizeof(CallGeneralStatic_v_i1_2), 730, InstructionFlags::None, InstructionKind::Other},
    {2028, 4, sizeof(CallGeneralStatic_i1_i1_2), 731, InstructionFlags::None, InstructionKind::Other},
    {2032, 4, sizeof(CallGeneralStatic_v_i1_3), 732, InstructionFlags::None, InstructionKind::Other},
    {2036, 5, sizeof(CallGeneralStatic_i1_i1_3), 733, InstructionFlags::None, InstructionKind::Other},
    {2041, 5, sizeof(CallGeneralStatic_v_i1_4), 734, InstructionFlags::None, InstructionKind::Other},
    {2046, 6, sizeof(CallGeneralStatic_i1_i1_4), 735, InstructionFlags::None, InstructionKind::Other},
    {2052, 2, sizeof(CallGeneralStatic_v_u1_1), 736, InstructionFlags::None, InstructionKind::Other},
    {2054, 3, sizeof(CallGeneralStatic_u1_u1_1), 737, InstructionFlags::None, InstructionKind::Other},
    {2057, 3, sizeof(CallGeneralStatic_v_u1_2), 738, InstructionFlags::None, InstructionKind::Other},
    {2060, 4, sizeof(CallGeneralStatic_u1_u1_2), 739, InstructionFlags::None, InstructionKind::Other},
    {2064, 4, sizeof(CallGeneralStatic_v_u1_3), 740, InstructionFlags::None, InstructionKind::Other},
    {2068, 5, sizeof(CallGeneralStatic_u1_u1_3), 741, InstructionFlags::None, InstructionKind::Other},
    {2073, 5, sizeof(CallGeneralStatic_v_u1_4), 742, InstructionFlags::None, InstructionKind::Other},
    {2078, 6, sizeof(CallGeneralStatic_u1_u1_4), 743, InstructionFlags::None, InstructionKind::Other},
    {2084, 2, sizeof(CallGeneralStatic_v_i2_1), 744, InstructionFlags::None, InstructionKind::Other},
    {2086, 3, sizeof(CallGeneralStatic_i2_i2_1), 745, InstructionFlags::None, InstructionKind::Other},
    {2089, 3, sizeof(CallGeneralStatic_v_i2_2), 746, InstructionFlags::None, InstructionKind::Other},
    {2092, 4, sizeof(CallGeneralStatic_i2_i2_2), 747, InstructionFlags::None, InstructionKind::Other},
    {2096, 4, sizeof(CallGeneralStatic_v_i2_3), 748, InstructionFlags::None, InstructionKind::Other},
    {2100, 5, sizeof(CallGeneralStatic_i2_i2_3), 749, InstructionFlags::None, InstructionKind::Other},
    {2105, 5, sizeof(CallGeneralStatic_v_i2_4), 750, InstructionFlags::None, InstructionKind::Other},
    {2110, 6, sizeof(CallGeneralStatic_i2_i2_4), 751, InstructionFlags::None, InstructionKind::Other},
    {2116, 2, sizeof(CallGeneralStatic_v_u2_1), 752, InstructionFlags::None, InstructionKind::Other},
    {2118, 3, sizeof(CallGeneralStatic_u2_u2_1), 753, InstructionFlags::None, InstructionKind::Other},
    {2121, 3, sizeof(CallGeneralStatic_v_u2_2), 754, InstructionFlags::None, InstructionKind::Other},
    {2124, 4, sizeof(CallGeneralStatic_u2_u2_2), 755, InstructionFlags::None, InstructionKind::Other},
    {2128, 4, sizeof(CallGeneralStatic_v_u2_3), 756, InstructionFlags::None, InstructionKind::Other},
    {2132, 5, sizeof(CallGeneralStatic_u2_u2_3), 757, InstructionFlags::None, InstructionKind::Other},
    {2137, 5, sizeof(CallGeneralStatic_v_u2_4), 758, InstructionFlags::None, InstructionKind::Other},
    {2142, 6, sizeof(CallGeneralStatic_u2_u2_4), 759, InstructionFlags::None, InstructionKind::Other},
    {2148, 2, sizeof(CallGeneralStatic_v_i4_1), 760, InstructionFlags::None, InstructionKind::Other},
    {2150, 3, sizeof(CallGeneralStatic_i4_i4_1), 761, InstructionFlags::None, InstructionKind::Other},
    {2153, 3, sizeof(CallGeneralStatic_v_i4_2), 762, InstructionFlags::None, InstructionKind::Other},
    {2156, 4, sizeof(CallGeneralStatic_i4_i4_2), 763, InstructionFlags::None, InstructionKind::Other},
    {2160, 4, sizeof(CallGeneralStatic_v_i4_3), 764, InstructionFlags::None, InstructionKind::Other},
    {2164, 5, sizeof(CallGeneralStatic_i4_i4_3), 765, InstructionFlags::None, InstructionKind::Other},
    {2169, 5, sizeof(CallGeneralStatic_v_i4_4), 766, InstructionFlags::None, InstructionKind::Other},
    {2174, 6, sizeof(CallGeneralStatic_i4_i4_4), 767, InstructionFlags::None, InstructionKind::Other},
    {2180, 2, sizeof(CallGeneralStatic_v_i8_1), 768, InstructionFlags::None, InstructionKind::Other},
    {2182, 3, sizeof(CallGeneralStatic_i8_i8_1), 769, InstructionFlags::None, InstructionKind::Other},
    {2185, 3, sizeof(CallGeneralStatic_v_i8_2), 770, InstructionFlags::None, InstructionKind::Other},
    {2188, 4, sizeof(CallGeneralStatic_i8_i8_2), 771, InstructionFlags::None, InstructionKind::Other},
    {2192, 4, sizeof(CallGeneralStatic_v_i8_3), 772, InstructionFlags::None, InstructionKind::Other},
    {2196, 5, sizeof(CallGeneralStatic_i8_i8_3), 773, InstructionFlags::None, InstructionKind::Other},
    {2201, 5, sizeof(CallGeneralStatic_v_i8_4), 774, InstructionFlags::None, InstructionKind::Other},
    {2206, 6, sizeof(CallGeneralStatic_i8_i8_4), 775, InstructionFlags::None, InstructionKind::Other},
    {2212, 2, sizeof(CallGeneralStatic_v_f4_1), 776, InstructionFlags::None, InstructionKind::Other},
    {2214, 3, sizeof(CallGeneralStatic_f4_f4_1), 777, InstructionFlags::None, InstructionKind::Other},
    {2217, 3, sizeof(CallGeneralStatic_v_f4_2), 778, InstructionFlags::None, InstructionKind::Other},
    {2220, 4, sizeof(CallGeneralStatic_f4_f4_2), 779, InstructionFlags::None, InstructionKind::Other},
    {2224, 4, sizeof(CallGeneralStatic_v_f4_3), 780, InstructionFlags::None, InstructionKind::Other},
    {2228, 5, sizeof(CallGeneralStatic_f4_f4_3), 781, InstructionFlags::None, InstructionKind::Other},
    {2233, 5, sizeof(CallGeneralStatic_v_f4_4), 782, InstructionFlags::None, InstructionKind::Other},
    {2238, 6, sizeof(CallGeneralStatic_f4_f4_4), 783, InstructionFlags::None, InstructionKind::Other},
    {2244, 2, sizeof(CallGeneralStatic_v_f8_1), 784, InstructionFlags::None, InstructionKind::Other},
    {2246, 3, sizeof(CallGeneralStatic_f8_f8_1), 785, InstructionFlags::None, InstructionKind::Other},
    {2249, 3, sizeof(CallGeneralStatic_v_f8_2), 786, InstructionFlags::None, InstructionKind::Other},
    {2252, 4, sizeof(CallGeneralStatic_f8_f8_2), 787, InstructionFlags::None, InstructionKind::Other},
    {2256, 4, sizeof(CallGeneralStatic_v_f8_3), 788, InstructionFlags::None, InstructionKind::Other},
    {2260, 5, sizeof(CallGeneralStatic_f8_f8_3), 789, InstructionFlags::None, InstructionKind::Other},
    {2265, 5, sizeof(CallGeneralStatic_v_f8_4), 790, InstructionFlags::None, InstructionKind::Other},
    {2270, 6, sizeof(CallGeneralStatic_f8_f8_4), 791, InstructionFlags::None, InstructionKind::Other},
    {2276, 2, sizeof(CallGeneralInstance_v_0), 792, InstructionFlags::None, InstructionKind::Other},
    {2278, 3, sizeof(CallGeneralInstance_i1_0), 793, InstructionFlags::None, InstructionKind::Other},
    {2281, 3, sizeof(CallGeneralInstance_u1_0), 794, InstructionFlags::None, InstructionKind::Other},
    {2284, 3, sizeof(CallGeneralInstance_i2_0), 795, InstructionFlags::None, InstructionKind::Other},
    {2287, 3, sizeof(CallGeneralInstance_u2_0), 796, InstructionFlags::None, InstructionKind::Other},
    {2290, 3, sizeof(CallGeneralInstance_i4_0), 797, InstructionFlags::None, InstructionKind::Other},
    {2293, 3, sizeof(CallGeneralInstance_i8_0), 798, InstructionFlags::None, InstructionKind::Other},
    {2296, 3, sizeof(CallGeneralInstance_f4_0), 799, InstructionFlags::None, InstructionKind::Other},
    {2299, 3, sizeof(CallGeneralInstance_f8_0), 800, InstructionFlags::None, InstructionKind::Other},
    {2302, 3, sizeof(CallGeneralInstance_v_i1_1), 801, InstructionFlags::None, InstructionKind::Other},
    {2305, 4, sizeof(CallGeneralInstance_i1_i1_1), 802, InstructionFlags::None, InstructionKind::Other},
    {2309, 4, sizeof(CallGeneralInstance_v_i1_2), 803, InstructionFlags::None, InstructionKind::Other},
    {2313, 5, sizeof(CallGeneralInstance_i1_i1_2), 804, InstructionFlags::None, InstructionKind::Other},
    {2318, 5, sizeof(CallGeneralInstance_v_i1_3), 805, InstructionFlags::None, InstructionKind::Other},
    {2323, 6, sizeof(CallGeneralInstance_i1_i1_3), 806, InstructionFlags::None, InstructionKind::Other},
    {2329, 6, sizeof(CallGeneralInstance_v_i1_4), 807, InstructionFlags::None, InstructionKind::Other},
    {2335, 7, sizeof(CallGeneralInstance_i1_i1_4), 808, InstructionFlags::None, InstructionKind::Other},
    {2342, 3, sizeof(CallGeneralInstance_v_u1_1), 809, InstructionFlags::None, InstructionKind::Other},
    {2345, 4, sizeof(CallGeneralInstance_u1_u1_1), 810, InstructionFlags::None, InstructionKind::Other},
    {2349, 4, sizeof(CallGeneralInstance_v_u1_2), 811, InstructionFlags::None, InstructionKind::Other},
    {2353, 5, sizeof(CallGeneralInstance_u1_u1_2), 812, InstructionFlags::None, InstructionKind::Other},
    {2358, 5, sizeof(CallGeneralInstance_v_u1_3), 813, InstructionFlags::None, InstructionKind::Other},
    {2363, 6, sizeof(CallGeneralInstance_u1_u1_3), 814, InstructionFlags::None, InstructionKind::Other},
    {2369, 6, sizeof(CallGeneralInstance_v_u1_4), 815, InstructionFlags::None, InstructionKind::Other},
    {2375, 7, sizeof(CallGeneralInstance_u1_u1_4), 816, InstructionFlags::None, InstructionKind::Other},
    {2382, 3, sizeof(CallGeneralInstance_v_i2_1), 817, InstructionFlags::None, InstructionKind::Other},
    {2385, 4, sizeof(CallGeneralInstance_i2_i2_1), 818, InstructionFlags::None, InstructionKind::Other},
    {2389, 4, sizeof(CallGeneralInstance_v_i2_2), 819, InstructionFlags::None, InstructionKind::Other},
    {2393, 5, sizeof(CallGeneralInstance_i2_i2_2), 820, InstructionFlags::None, InstructionKind::Other},
    {2398, 5, sizeof(CallGeneralInstance_v_i2_3), 821, InstructionFlags::None, InstructionKind::Other},
    {2403, 6, sizeof(CallGeneralInstance_i2_i2_3), 822, InstructionFlags::None, InstructionKind::Other},
    {2409, 6, sizeof(CallGeneralInstance_v_i2_4), 823, InstructionFlags::None, InstructionKind::Other},
    {2415, 7, sizeof(CallGeneralInstance_i2_i2_4), 824, InstructionFlags::None, InstructionKind::Other},
    {2422, 3, sizeof(CallGeneralInstance_v_u2_1), 825, InstructionFlags::None, InstructionKind::Other},
    {2425, 4, sizeof(CallGeneralInstance_u2_u2_1), 826, InstructionFlags::None, InstructionKind::Other},
    {2429, 4, sizeof(CallGeneralInstance_v_u2_2), 827, InstructionFlags::None, InstructionKind::Other},
    {2433, 5, sizeof(CallGeneralInstance_u2_u2_2), 828, InstructionFlags::None, InstructionKind::Other},
    {2438, 5, sizeof(CallGeneralInstance_v_u2_3), 829, InstructionFlags::None, InstructionKind::Other},
    {2443, 6, sizeof(CallGeneralInstance_u2_u2_3), 830, InstructionFlags::None, InstructionKind::Other},
    {2449, 6, sizeof(CallGeneralInstance_v_u2_4), 831, InstructionFlags::None, InstructionKind::Other},
    {2455, 7, sizeof(CallGeneralInstance_u2_u2_4), 832, InstructionFlags::None, InstructionKind::Other},
    {2462, 3, sizeof(CallGeneralInstance_v_i4_1), 833, InstructionFlags::None, InstructionKind::Other},
    {2465, 4, sizeof(CallGeneralInstance_i4_i4_1), 834, InstructionFlags::None, InstructionKind::Other},
    {2469, 4, sizeof(CallGeneralInstance_v_i4_2), 835, InstructionFlags::None, InstructionKind::Other},
    {2473, 5, sizeof(CallGeneralInstance_i4_i4_2), 836, InstructionFlags::None, InstructionKind::Other},
    {2478, 5, sizeof(CallGeneralInstance_v_i4_3), 837, InstructionFlags::None, InstructionKind::Other},
    {2483, 6, sizeof(CallGeneralInstance_i4_i4_3), 838, InstructionFlags::None, InstructionKind::Other},
    {2489, 6, sizeof(CallGeneralInstance_v_i4_4), 839, InstructionFlags::None, InstructionKind::Other},
    {2495, 7, sizeof(CallGeneralInstance_i4_i4_4), 840, InstructionFlags::None, InstructionKind::Other},
    {2502, 3, sizeof(CallGeneralInstance_v_i8_1), 841, InstructionFlags::None, InstructionKind::Other},
    {2505, 4, sizeof(CallGeneralInstance_i8_i8_1), 842, InstructionFlags::None, InstructionKind::Other},
    {2509, 4, sizeof(CallGeneralInstance_v_i8_2), 843, InstructionFlags::None, InstructionKind::Other},
    {2513, 5, sizeof(CallGeneralInstance_i8_i8_2), 844, InstructionFlags::None, InstructionKind::Other},
    {2518, 5, sizeof(CallGeneralInstance_v_i8_3), 845, InstructionFlags::None, InstructionKind::Other},
    {2523, 6, sizeof(CallGeneralInstance_i8_i8_3), 846, InstructionFlags::None, InstructionKind::Other},
    {2529, 6, sizeof(CallGeneralInstance_v_i8_4), 847, InstructionFlags::None, InstructionKind::Other},
    {2535, 7, sizeof(CallGeneralInstance_i8_i8_4), 848, InstructionFlags::None, InstructionKind::Other},
    {2542, 3, sizeof(CallGeneralInstance_v_f4_1), 849, InstructionFlags::None, InstructionKind::Other},
    {2545, 4, sizeof(CallGeneralInstance_f4_f4_1), 850, InstructionFlags::None, InstructionKind::Other},
    {2549, 4, sizeof(CallGeneralInstance_v_f4_2), 851, InstructionFlags::None, InstructionKind::Other},
    {2553, 5, sizeof(CallGeneralInstance_f4_f4_2), 852, InstructionFlags::None, InstructionKind::Other},
    {2558, 5, sizeof(CallGeneralInstance_v_f4_3), 853, InstructionFlags::None, InstructionKind::Other},
    {2563, 6, sizeof(CallGeneralInstance_f4_f4_3), 854, InstructionFlags::None, InstructionKind::Other},
    {2569, 6, sizeof(CallGeneralInstance_v_f4_4), 855, InstructionFlags::None, InstructionKind::Other},
    {2575, 7, sizeof(CallGeneralInstance_f4_f4_4), 856, InstructionFlags::None, InstructionKind::Other},
    {2582, 3, sizeof(CallGeneralInstance_v_f8_1), 857, InstructionFlags::None, InstructionKind::Other},
    {2585, 4, sizeof(CallGeneralInstance_f8_f8_1), 858, InstructionFlags::None, InstructionKind::Other},
    {2589, 4, sizeof(CallGeneralInstance_v_f8_2), 859, InstructionFlags::None, InstructionKind::Other},
    {2593, 5, sizeof(CallGeneralInstance_f8_f8_2), 860, InstructionFlags::None, InstructionKind::Other},
    {2598, 5, sizeof(CallGeneralInstance_v_f8_3), 861, InstructionFlags::None, InstructionKind::Other},
    {2603, 6, sizeof(CallGeneralInstance_f8_f8_3), 862, InstructionFlags::None, InstructionKind::Other},
    {2609, 6, sizeof(CallGeneralInstance_v_f8_4), 863, InstructionFlags::None, InstructionKind::Other},
    {2615, 7, sizeof(CallGeneralInstance_f8_f8_4), 864, InstructionFlags::None, InstructionKind::Other},
    {2622, 2, sizeof(LdsfldDirectI1), 865, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2624, 2, sizeof(LdsfldDirectU1), 866, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2626, 2, sizeof(LdsfldDirectI2), 867, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2628, 2, sizeof(LdsfldDirectU2), 868, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2630, 2, sizeof(LdsfldDirectI4), 869, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2632, 2, sizeof(LdsfldDirectI8), 870, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2634, 2, sizeof(LdsfldDirect8), 871, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2636, 2, sizeof(LdsfldDirect12), 872, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2638, 2, sizeof(LdsfldDirect16), 873, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2640, 2, sizeof(LdsfldaDirect), 874, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2642, 3, sizeof(LdsfldDirectAny), 875, InstructionFlags::WritesFrameArg1, InstructionKind::Other},
    {2645, 2, sizeof(StsfldDirectI1), 876, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2647, 2, sizeof(StsfldDirectI2), 877, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2649, 2, sizeof(StsfldDirectI4), 878, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2651, 2, sizeof(StsfldDirectI8), 879, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2653, 2, sizeof(StsfldDirectRef), 880, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2655, 2, sizeof(StsfldDirect8), 881, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2657, 2, sizeof(StsfldDirect12), 882, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2659, 2, sizeof(StsfldDirect16), 883, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2661, 3, sizeof(StsfldDirectAny), 884, InstructionFlags::NoFrameWrite, InstructionKind::Other},
    {2664, 3, sizeof(StsfldDirectAnyRef), 885, InstructionFlags::NoFrameWrite, InstructionKind::Other},

    //!!!}}INSTRUCTION_META_INFOS
};

OpcodeVariantInfo g_opcodeVariantInfos[] = {
    //!!!{{OPCODE_VARIANT_INFOS
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLocI4, (uint16_t)0xFFFFu},                                  // LdLocI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLocI8, (uint16_t)0xFFFFu},                                  // LdLocI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdNull, (uint16_t)0xFFFFu},                                   // LdNull
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdcI4I1, (uint16_t)0xFFFFu},                                  // LdcI4I1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdcI4I2, (uint16_t)0xFFFFu},                                  // LdcI4I2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdcI4I4, (uint16_t)0xFFFFu},                                  // LdcI4I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Br, (uint16_t)0xFFFFu},                                       // Br
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BrTrueI4, (uint16_t)0xFFFFu},                                 // BrTrueI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BrFalseI4, (uint16_t)0xFFFFu},                                // BrFalseI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddI4, (uint16_t)0xFFFFu},                                    // AddI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubI4, (uint16_t)0xFFFFu},                                    // SubI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulI4, (uint16_t)0xFFFFu},                                    // MulI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldI4, (uint16_t)0xFFFFu},                                  // LdfldI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldI8, (uint16_t)0xFFFFu},                                  // LdfldI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldI4, (uint16_t)0xFFFFu},                                  // StfldI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldRef, (uint16_t)OpcodeEnum::StfldRef_L},                  // StfldRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RetVoid, (uint16_t)0xFFFFu},                                  // RetVoid
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RetI4, (uint16_t)0xFFFFu},                                    // RetI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RetI8, (uint16_t)0xFFFFu},                                    // RetI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterp_void, (uint16_t)0xFFFFu},                          // CallInterp_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterp_ret, (uint16_t)0xFFFFu},                           // CallInterp_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Nop, (uint16_t)0xFFFFu},                                      // Nop
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitLocals1, (uint16_t)0xFFFFu},                              // InitLocals1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitLocals2, (uint16_t)0xFFFFu},                              // InitLocals2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitLocals3, (uint16_t)0xFFFFu},                              // InitLocals3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitLocals4, (uint16_t)0xFFFFu},                              // InitLocals4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitLocals, (uint16_t)0xFFFFu},                               // InitLocals
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Arglist, (uint16_t)0xFFFFu},                                  // Arglist
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLocI1, (uint16_t)0xFFFFu},                                  // LdLocI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLocU1, (uint16_t)0xFFFFu},                                  // LdLocU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLocI2, (uint16_t)0xFFFFu},                                  // LdLocI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLocU2, (uint16_t)0xFFFFu},                                  // LdLocU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLoc16, (uint16_t)0xFFFFu},                                  // LdLoc16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLoc24, (uint16_t)0xFFFFu},                                  // LdLoc24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLoc32, (uint16_t)0xFFFFu},                                  // LdLoc32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLocAny, (uint16_t)0xFFFFu},                                 // LdLocAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLoca, (uint16_t)0xFFFFu},                                   // LdLoca
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLocI1, (uint16_t)0xFFFFu},                                  // StLocI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLocI2, (uint16_t)0xFFFFu},                                  // StLocI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLocI4, (uint16_t)0xFFFFu},                                  // StLocI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLocI8, (uint16_t)0xFFFFu},                                  // StLocI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLoc16, (uint16_t)0xFFFFu},                                  // StLoc16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLoc24, (uint16_t)0xFFFFu},                                  // StLoc24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLoc32, (uint16_t)0xFFFFu},                                  // StLoc32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StLocAny, (uint16_t)0xFFFFu},                                 // StLocAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdcI8I1, (uint16_t)0xFFFFu},                                  // LdcI8I1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdcI8I2, (uint16_t)0xFFFFu},                                  // LdcI8I2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdcI8I4, (uint16_t)0xFFFFu},                                  // LdcI8I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdcI8I8, (uint16_t)0xFFFFu},                                  // LdcI8I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StcI4, (uint16_t)0xFFFFu},                                    // StcI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StcI8, (uint16_t)0xFFFFu},                                    // StcI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StcI4I1, (uint16_t)0xFFFFu},                                  // StcI4I1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StcI4I2, (uint16_t)0xFFFFu},                                  // StcI4I2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StcI8I1, (uint16_t)0xFFFFu},                                  // StcI8I1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StcI8I2, (uint16_t)0xFFFFu},                                  // StcI8I2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdStr, (uint16_t)0xFFFFu},                                    // LdStr
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BrTrueI8, (uint16_t)0xFFFFu},                                 // BrTrueI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BrFalseI8, (uint16_t)0xFFFFu},                                // BrFalseI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqI4, (uint16_t)0xFFFFu},                                    // BeqI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqI8, (uint16_t)0xFFFFu},                                    // BeqI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqR4, (uint16_t)0xFFFFu},                                    // BeqR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqR8, (uint16_t)0xFFFFu},                                    // BeqR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeI4, (uint16_t)0xFFFFu},                                    // BgeI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeI8, (uint16_t)0xFFFFu},                                    // BgeI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeR4, (uint16_t)0xFFFFu},                                    // BgeR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeR8, (uint16_t)0xFFFFu},                                    // BgeR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtI4, (uint16_t)0xFFFFu},                                    // BgtI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtI8, (uint16_t)0xFFFFu},                                    // BgtI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtR4, (uint16_t)0xFFFFu},                                    // BgtR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtR8, (uint16_t)0xFFFFu},                                    // BgtR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleI4, (uint16_t)0xFFFFu},                                    // BleI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleI8, (uint16_t)0xFFFFu},                                    // BleI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleR4, (uint16_t)0xFFFFu},                                    // BleR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleR8, (uint16_t)0xFFFFu},                                    // BleR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltI4, (uint16_t)0xFFFFu},                                    // BltI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltI8, (uint16_t)0xFFFFu},                                    // BltI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltR4, (uint16_t)0xFFFFu},                                    // BltR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltR8, (uint16_t)0xFFFFu},                                    // BltR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnI4, (uint16_t)0xFFFFu},                                  // BneUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnI8, (uint16_t)0xFFFFu},                                  // BneUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnR4, (uint16_t)0xFFFFu},                                  // BneUnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnR8, (uint16_t)0xFFFFu},                                  // BneUnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnI4, (uint16_t)0xFFFFu},                                  // BgeUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnI8, (uint16_t)0xFFFFu},                                  // BgeUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnR4, (uint16_t)0xFFFFu},                                  // BgeUnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnR8, (uint16_t)0xFFFFu},                                  // BgeUnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnI4, (uint16_t)0xFFFFu},                                  // BgtUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnI8, (uint16_t)0xFFFFu},                                  // BgtUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnR4, (uint16_t)0xFFFFu},                                  // BgtUnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnR8, (uint16_t)0xFFFFu},                                  // BgtUnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnI4, (uint16_t)0xFFFFu},                                  // BleUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnI8, (uint16_t)0xFFFFu},                                  // BleUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnR4, (uint16_t)0xFFFFu},                                  // BleUnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnR8, (uint16_t)0xFFFFu},                                  // BleUnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnI4, (uint16_t)0xFFFFu},                                  // BltUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnI8, (uint16_t)0xFFFFu},                                  // BltUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnR4, (uint16_t)0xFFFFu},                                  // BltUnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnR8, (uint16_t)0xFFFFu},                                  // BltUnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Switch, (uint16_t)0xFFFFu},                                   // Switch
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndI1, (uint16_t)0xFFFFu},                                  // LdIndI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndU1, (uint16_t)0xFFFFu},                                  // LdIndU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndI2, (uint16_t)0xFFFFu},                                  // LdIndI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndI2Unaligned, (uint16_t)0xFFFFu},                         // LdIndI2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndU2, (uint16_t)0xFFFFu},                                  // LdIndU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndU2Unaligned, (uint16_t)0xFFFFu},                         // LdIndU2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndI4, (uint16_t)0xFFFFu},                                  // LdIndI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndI4Unaligned, (uint16_t)0xFFFFu},                         // LdIndI4Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndI8, (uint16_t)0xFFFFu},                                  // LdIndI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdIndI8Unaligned, (uint16_t)0xFFFFu},                         // LdIndI8Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI1, (uint16_t)0xFFFFu},                                  // StIndI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI2, (uint16_t)0xFFFFu},                                  // StIndI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI2Unaligned, (uint16_t)0xFFFFu},                         // StIndI2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI4, (uint16_t)0xFFFFu},                                  // StIndI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI4Unaligned, (uint16_t)0xFFFFu},                         // StIndI4Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI8, (uint16_t)0xFFFFu},                                  // StIndI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI8Unaligned, (uint16_t)0xFFFFu},                         // StIndI8Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI8I4, (uint16_t)0xFFFFu},                                // StIndI8I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI8I4Unaligned, (uint16_t)0xFFFFu},                       // StIndI8I4Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI8U4, (uint16_t)0xFFFFu},                                // StIndI8U4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndI8U4Unaligned, (uint16_t)0xFFFFu},                       // StIndI8U4Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StIndRef, (uint16_t)0xFFFFu},                                 // StIndRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddI8, (uint16_t)0xFFFFu},                                    // AddI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddR4, (uint16_t)0xFFFFu},                                    // AddR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddR8, (uint16_t)0xFFFFu},                                    // AddR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubI8, (uint16_t)0xFFFFu},                                    // SubI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubR4, (uint16_t)0xFFFFu},                                    // SubR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubR8, (uint16_t)0xFFFFu},                                    // SubR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulI8, (uint16_t)0xFFFFu},                                    // MulI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulR4, (uint16_t)0xFFFFu},                                    // MulR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulR8, (uint16_t)0xFFFFu},                                    // MulR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivI4, (uint16_t)0xFFFFu},                                    // DivI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivI8, (uint16_t)0xFFFFu},                                    // DivI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivR4, (uint16_t)0xFFFFu},                                    // DivR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivR8, (uint16_t)0xFFFFu},                                    // DivR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivUnI4, (uint16_t)0xFFFFu},                                  // DivUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivUnI8, (uint16_t)0xFFFFu},                                  // DivUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemI4, (uint16_t)0xFFFFu},                                    // RemI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemI8, (uint16_t)0xFFFFu},                                    // RemI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemR4, (uint16_t)0xFFFFu},                                    // RemR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemR8, (uint16_t)0xFFFFu},                                    // RemR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemUnI4, (uint16_t)0xFFFFu},                                  // RemUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemUnI8, (uint16_t)0xFFFFu},                                  // RemUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AndI4, (uint16_t)0xFFFFu},                                    // AndI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AndI8, (uint16_t)0xFFFFu},                                    // AndI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::OrI4, (uint16_t)0xFFFFu},                                     // OrI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::OrI8, (uint16_t)0xFFFFu},                                     // OrI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::XorI4, (uint16_t)0xFFFFu},                                    // XorI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::XorI8, (uint16_t)0xFFFFu},                                    // XorI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShlI4, (uint16_t)0xFFFFu},                                    // ShlI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShlI8, (uint16_t)0xFFFFu},                                    // ShlI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrI4, (uint16_t)0xFFFFu},                                    // ShrI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrI8, (uint16_t)0xFFFFu},                                    // ShrI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrUnI4, (uint16_t)0xFFFFu},                                  // ShrUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrUnI8, (uint16_t)0xFFFFu},                                  // ShrUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddI4Imm, (uint16_t)0xFFFFu},                                 // AddI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddI8Imm, (uint16_t)0xFFFFu},                                 // AddI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddR4Imm, (uint16_t)0xFFFFu},                                 // AddR4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddR8Imm, (uint16_t)0xFFFFu},                                 // AddR8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubI4Imm, (uint16_t)0xFFFFu},                                 // SubI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubI8Imm, (uint16_t)0xFFFFu},                                 // SubI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubR4Imm, (uint16_t)0xFFFFu},                                 // SubR4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubR8Imm, (uint16_t)0xFFFFu},                                 // SubR8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulI4Imm, (uint16_t)0xFFFFu},                                 // MulI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulI8Imm, (uint16_t)0xFFFFu},                                 // MulI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulR4Imm, (uint16_t)0xFFFFu},                                 // MulR4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulR8Imm, (uint16_t)0xFFFFu},                                 // MulR8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivI4Imm, (uint16_t)0xFFFFu},                                 // DivI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivI8Imm, (uint16_t)0xFFFFu},                                 // DivI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivR4Imm, (uint16_t)0xFFFFu},                                 // DivR4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivR8Imm, (uint16_t)0xFFFFu},                                 // DivR8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemI4Imm, (uint16_t)0xFFFFu},                                 // RemI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemI8Imm, (uint16_t)0xFFFFu},                                 // RemI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemR4Imm, (uint16_t)0xFFFFu},                                 // RemR4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemR8Imm, (uint16_t)0xFFFFu},                                 // RemR8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivUnI4Imm, (uint16_t)0xFFFFu},                               // DivUnI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivUnI8Imm, (uint16_t)0xFFFFu},                               // DivUnI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemUnI4Imm, (uint16_t)0xFFFFu},                               // RemUnI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemUnI8Imm, (uint16_t)0xFFFFu},                               // RemUnI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AndI4Imm, (uint16_t)0xFFFFu},                                 // AndI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AndI8Imm, (uint16_t)0xFFFFu},                                 // AndI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::OrI4Imm, (uint16_t)0xFFFFu},                                  // OrI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::OrI8Imm, (uint16_t)0xFFFFu},                                  // OrI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::XorI4Imm, (uint16_t)0xFFFFu},                                 // XorI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::XorI8Imm, (uint16_t)0xFFFFu},                                 // XorI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddI4ImmI1, (uint16_t)0xFFFFu},                               // AddI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubI4ImmI1, (uint16_t)0xFFFFu},                               // SubI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulI4ImmI1, (uint16_t)0xFFFFu},                               // MulI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivI4ImmI1, (uint16_t)0xFFFFu},                               // DivI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemI4ImmI1, (uint16_t)0xFFFFu},                               // RemI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivUnI4ImmI1, (uint16_t)0xFFFFu},                             // DivUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemUnI4ImmI1, (uint16_t)0xFFFFu},                             // RemUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AndI4ImmI1, (uint16_t)0xFFFFu},                               // AndI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::OrI4ImmI1, (uint16_t)0xFFFFu},                                // OrI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::XorI4ImmI1, (uint16_t)0xFFFFu},                               // XorI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShlI4ImmI1, (uint16_t)0xFFFFu},                               // ShlI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrI4ImmI1, (uint16_t)0xFFFFu},                               // ShrI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrUnI4ImmI1, (uint16_t)0xFFFFu},                             // ShrUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddI8ImmI1, (uint16_t)0xFFFFu},                               // AddI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubI8ImmI1, (uint16_t)0xFFFFu},                               // SubI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulI8ImmI1, (uint16_t)0xFFFFu},                               // MulI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivI8ImmI1, (uint16_t)0xFFFFu},                               // DivI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemI8ImmI1, (uint16_t)0xFFFFu},                               // RemI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::DivUnI8ImmI1, (uint16_t)0xFFFFu},                             // DivUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RemUnI8ImmI1, (uint16_t)0xFFFFu},                             // RemUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AndI8ImmI1, (uint16_t)0xFFFFu},                               // AndI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::OrI8ImmI1, (uint16_t)0xFFFFu},                                // OrI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::XorI8ImmI1, (uint16_t)0xFFFFu},                               // XorI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShlI8ImmI1, (uint16_t)0xFFFFu},                               // ShlI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrI8ImmI1, (uint16_t)0xFFFFu},                               // ShrI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ShrUnI8ImmI1, (uint16_t)0xFFFFu},                             // ShrUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqI4Imm, (uint16_t)0xFFFFu},                                 // BeqI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqI4ImmI1, (uint16_t)0xFFFFu},                               // BeqI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnI4Imm, (uint16_t)0xFFFFu},                               // BneUnI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnI4ImmI1, (uint16_t)0xFFFFu},                             // BneUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeI4Imm, (uint16_t)0xFFFFu},                                 // BgeI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeI4ImmI1, (uint16_t)0xFFFFu},                               // BgeI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtI4Imm, (uint16_t)0xFFFFu},                                 // BgtI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtI4ImmI1, (uint16_t)0xFFFFu},                               // BgtI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleI4Imm, (uint16_t)0xFFFFu},                                 // BleI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleI4ImmI1, (uint16_t)0xFFFFu},                               // BleI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltI4Imm, (uint16_t)0xFFFFu},                                 // BltI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltI4ImmI1, (uint16_t)0xFFFFu},                               // BltI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnI4Imm, (uint16_t)0xFFFFu},                               // BgeUnI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnI4ImmI1, (uint16_t)0xFFFFu},                             // BgeUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnI4Imm, (uint16_t)0xFFFFu},                               // BgtUnI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnI4ImmI1, (uint16_t)0xFFFFu},                             // BgtUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnI4Imm, (uint16_t)0xFFFFu},                               // BleUnI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnI4ImmI1, (uint16_t)0xFFFFu},                             // BleUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnI4Imm, (uint16_t)0xFFFFu},                               // BltUnI4Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnI4ImmI1, (uint16_t)0xFFFFu},                             // BltUnI4ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqI8Imm, (uint16_t)0xFFFFu},                                 // BeqI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BeqI8ImmI1, (uint16_t)0xFFFFu},                               // BeqI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnI8Imm, (uint16_t)0xFFFFu},                               // BneUnI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BneUnI8ImmI1, (uint16_t)0xFFFFu},                             // BneUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeI8Imm, (uint16_t)0xFFFFu},                                 // BgeI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeI8ImmI1, (uint16_t)0xFFFFu},                               // BgeI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtI8Imm, (uint16_t)0xFFFFu},                                 // BgtI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtI8ImmI1, (uint16_t)0xFFFFu},                               // BgtI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleI8Imm, (uint16_t)0xFFFFu},                                 // BleI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleI8ImmI1, (uint16_t)0xFFFFu},                               // BleI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltI8Imm, (uint16_t)0xFFFFu},                                 // BltI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltI8ImmI1, (uint16_t)0xFFFFu},                               // BltI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnI8Imm, (uint16_t)0xFFFFu},                               // BgeUnI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgeUnI8ImmI1, (uint16_t)0xFFFFu},                             // BgeUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnI8Imm, (uint16_t)0xFFFFu},                               // BgtUnI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BgtUnI8ImmI1, (uint16_t)0xFFFFu},                             // BgtUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnI8Imm, (uint16_t)0xFFFFu},                               // BleUnI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BleUnI8ImmI1, (uint16_t)0xFFFFu},                             // BleUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnI8Imm, (uint16_t)0xFFFFu},                               // BltUnI8Imm
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BltUnI8ImmI1, (uint16_t)0xFFFFu},                             // BltUnI8ImmI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NegI4, (uint16_t)0xFFFFu},                                    // NegI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NegI8, (uint16_t)0xFFFFu},                                    // NegI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NegR4, (uint16_t)0xFFFFu},                                    // NegR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NegR8, (uint16_t)0xFFFFu},                                    // NegR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NotI4, (uint16_t)0xFFFFu},                                    // NotI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NotI8, (uint16_t)0xFFFFu},                                    // NotI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddOvfI4, (uint16_t)0xFFFFu},                                 // AddOvfI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddOvfI8, (uint16_t)0xFFFFu},                                 // AddOvfI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddOvfUnI4, (uint16_t)0xFFFFu},                               // AddOvfUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AddOvfUnI8, (uint16_t)0xFFFFu},                               // AddOvfUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulOvfI4, (uint16_t)0xFFFFu},                                 // MulOvfI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulOvfI8, (uint16_t)0xFFFFu},                                 // MulOvfI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulOvfUnI4, (uint16_t)0xFFFFu},                               // MulOvfUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MulOvfUnI8, (uint16_t)0xFFFFu},                               // MulOvfUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubOvfI4, (uint16_t)0xFFFFu},                                 // SubOvfI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubOvfI8, (uint16_t)0xFFFFu},                                 // SubOvfI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubOvfUnI4, (uint16_t)0xFFFFu},                               // SubOvfUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SubOvfUnI8, (uint16_t)0xFFFFu},                               // SubOvfUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI1I4, (uint16_t)0xFFFFu},                                 // ConvI1I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI1I8, (uint16_t)0xFFFFu},                                 // ConvI1I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI1R4, (uint16_t)0xFFFFu},                                 // ConvI1R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI1R8, (uint16_t)0xFFFFu},                                 // ConvI1R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU1I4, (uint16_t)0xFFFFu},                                 // ConvU1I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU1I8, (uint16_t)0xFFFFu},                                 // ConvU1I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU1R4, (uint16_t)0xFFFFu},                                 // ConvU1R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU1R8, (uint16_t)0xFFFFu},                                 // ConvU1R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI2I4, (uint16_t)0xFFFFu},                                 // ConvI2I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI2I8, (uint16_t)0xFFFFu},                                 // ConvI2I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI2R4, (uint16_t)0xFFFFu},                                 // ConvI2R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI2R8, (uint16_t)0xFFFFu},                                 // ConvI2R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU2I4, (uint16_t)0xFFFFu},                                 // ConvU2I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU2I8, (uint16_t)0xFFFFu},                                 // ConvU2I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU2R4, (uint16_t)0xFFFFu},                                 // ConvU2R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU2R8, (uint16_t)0xFFFFu},                                 // ConvU2R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI4I8, (uint16_t)0xFFFFu},                                 // ConvI4I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI4R4, (uint16_t)0xFFFFu},                                 // ConvI4R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI4R8, (uint16_t)0xFFFFu},                                 // ConvI4R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU4I8, (uint16_t)0xFFFFu},                                 // ConvU4I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU4R4, (uint16_t)0xFFFFu},                                 // ConvU4R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU4R8, (uint16_t)0xFFFFu},                                 // ConvU4R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI8I4, (uint16_t)0xFFFFu},                                 // ConvI8I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI8U4, (uint16_t)0xFFFFu},                                 // ConvI8U4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI8R4, (uint16_t)0xFFFFu},                                 // ConvI8R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvI8R8, (uint16_t)0xFFFFu},                                 // ConvI8R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU8I4, (uint16_t)0xFFFFu},                                 // ConvU8I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU8R4, (uint16_t)0xFFFFu},                                 // ConvU8R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvU8R8, (uint16_t)0xFFFFu},                                 // ConvU8R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvR4I4, (uint16_t)0xFFFFu},                                 // ConvR4I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvR4I8, (uint16_t)0xFFFFu},                                 // ConvR4I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvR4R8, (uint16_t)0xFFFFu},                                 // ConvR4R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvR8I4, (uint16_t)0xFFFFu},                                 // ConvR8I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvR8I8, (uint16_t)0xFFFFu},                                 // ConvR8I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvR8R4, (uint16_t)0xFFFFu},                                 // ConvR8R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1I4, (uint16_t)0xFFFFu},                              // ConvOvfI1I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1I8, (uint16_t)0xFFFFu},                              // ConvOvfI1I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1R4, (uint16_t)0xFFFFu},                              // ConvOvfI1R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1R8, (uint16_t)0xFFFFu},                              // ConvOvfI1R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1I4, (uint16_t)0xFFFFu},                              // ConvOvfU1I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1I8, (uint16_t)0xFFFFu},                              // ConvOvfU1I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1R4, (uint16_t)0xFFFFu},                              // ConvOvfU1R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1R8, (uint16_t)0xFFFFu},                              // ConvOvfU1R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2I4, (uint16_t)0xFFFFu},                              // ConvOvfI2I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2I8, (uint16_t)0xFFFFu},                              // ConvOvfI2I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2R4, (uint16_t)0xFFFFu},                              // ConvOvfI2R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2R8, (uint16_t)0xFFFFu},                              // ConvOvfI2R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2I4, (uint16_t)0xFFFFu},                              // ConvOvfU2I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2I8, (uint16_t)0xFFFFu},                              // ConvOvfU2I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2R4, (uint16_t)0xFFFFu},                              // ConvOvfU2R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2R8, (uint16_t)0xFFFFu},                              // ConvOvfU2R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI4I8, (uint16_t)0xFFFFu},                              // ConvOvfI4I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI4R4, (uint16_t)0xFFFFu},                              // ConvOvfI4R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI4R8, (uint16_t)0xFFFFu},                              // ConvOvfI4R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU4I4, (uint16_t)0xFFFFu},                              // ConvOvfU4I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU4I8, (uint16_t)0xFFFFu},                              // ConvOvfU4I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU4R4, (uint16_t)0xFFFFu},                              // ConvOvfU4R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU4R8, (uint16_t)0xFFFFu},                              // ConvOvfU4R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI8R4, (uint16_t)0xFFFFu},                              // ConvOvfI8R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI8R8, (uint16_t)0xFFFFu},                              // ConvOvfI8R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU8I4, (uint16_t)0xFFFFu},                              // ConvOvfU8I4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU8I8, (uint16_t)0xFFFFu},                              // ConvOvfU8I8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU8R4, (uint16_t)0xFFFFu},                              // ConvOvfU8R4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU8R8, (uint16_t)0xFFFFu},                              // ConvOvfU8R8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1UnI4, (uint16_t)0xFFFFu},                            // ConvOvfI1UnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1UnI8, (uint16_t)0xFFFFu},                            // ConvOvfI1UnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1UnR4, (uint16_t)0xFFFFu},                            // ConvOvfI1UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI1UnR8, (uint16_t)0xFFFFu},                            // ConvOvfI1UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1UnI4, (uint16_t)0xFFFFu},                            // ConvOvfU1UnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1UnI8, (uint16_t)0xFFFFu},                            // ConvOvfU1UnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1UnR4, (uint16_t)0xFFFFu},                            // ConvOvfU1UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU1UnR8, (uint16_t)0xFFFFu},                            // ConvOvfU1UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2UnI4, (uint16_t)0xFFFFu},                            // ConvOvfI2UnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2UnI8, (uint16_t)0xFFFFu},                            // ConvOvfI2UnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2UnR4, (uint16_t)0xFFFFu},                            // ConvOvfI2UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI2UnR8, (uint16_t)0xFFFFu},                            // ConvOvfI2UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2UnI4, (uint16_t)0xFFFFu},                            // ConvOvfU2UnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2UnI8, (uint16_t)0xFFFFu},                            // ConvOvfU2UnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2UnR4, (uint16_t)0xFFFFu},                            // ConvOvfU2UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU2UnR8, (uint16_t)0xFFFFu},                            // ConvOvfU2UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI4UnI4, (uint16_t)0xFFFFu},                            // ConvOvfI4UnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI4UnI8, (uint16_t)0xFFFFu},                            // ConvOvfI4UnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI4UnR4, (uint16_t)0xFFFFu},                            // ConvOvfI4UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI4UnR8, (uint16_t)0xFFFFu},                            // ConvOvfI4UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU4UnI8, (uint16_t)0xFFFFu},                            // ConvOvfU4UnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU4UnR4, (uint16_t)0xFFFFu},                            // ConvOvfU4UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU4UnR8, (uint16_t)0xFFFFu},                            // ConvOvfU4UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI8UnI8, (uint16_t)0xFFFFu},                            // ConvOvfI8UnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI8UnR4, (uint16_t)0xFFFFu},                            // ConvOvfI8UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfI8UnR8, (uint16_t)0xFFFFu},                            // ConvOvfI8UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU8UnR4, (uint16_t)0xFFFFu},                            // ConvOvfU8UnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::ConvOvfU8UnR8, (uint16_t)0xFFFFu},                            // ConvOvfU8UnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CeqI4, (uint16_t)0xFFFFu},                                    // CeqI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CeqI8, (uint16_t)0xFFFFu},                                    // CeqI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CeqR4, (uint16_t)0xFFFFu},                                    // CeqR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CeqR8, (uint16_t)0xFFFFu},                                    // CeqR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtI4, (uint16_t)0xFFFFu},                                    // CgtI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtI8, (uint16_t)0xFFFFu},                                    // CgtI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtR4, (uint16_t)0xFFFFu},                                    // CgtR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtR8, (uint16_t)0xFFFFu},                                    // CgtR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtUnI4, (uint16_t)0xFFFFu},                                  // CgtUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtUnI8, (uint16_t)0xFFFFu},                                  // CgtUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtUnR4, (uint16_t)0xFFFFu},                                  // CgtUnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CgtUnR8, (uint16_t)0xFFFFu},                                  // CgtUnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltI4, (uint16_t)0xFFFFu},                                    // CltI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltI8, (uint16_t)0xFFFFu},                                    // CltI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltR4, (uint16_t)0xFFFFu},                                    // CltR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltR8, (uint16_t)0xFFFFu},                                    // CltR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltUnI4, (uint16_t)0xFFFFu},                                  // CltUnI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltUnI8, (uint16_t)0xFFFFu},                                  // CltUnI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltUnR4, (uint16_t)0xFFFFu},                                  // CltUnR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CltUnR8, (uint16_t)0xFFFFu},                                  // CltUnR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjI1, (uint16_t)0xFFFFu},                                // InitObjI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjI2, (uint16_t)0xFFFFu},                                // InitObjI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjI2Unaligned, (uint16_t)0xFFFFu},                       // InitObjI2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjI4, (uint16_t)0xFFFFu},                                // InitObjI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjI4Unaligned, (uint16_t)0xFFFFu},                       // InitObjI4Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjI8, (uint16_t)0xFFFFu},                                // InitObjI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjI8Unaligned, (uint16_t)0xFFFFu},                       // InitObjI8Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObj12, (uint16_t)0xFFFFu},                                // InitObj12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObj16, (uint16_t)0xFFFFu},                                // InitObj16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObj20, (uint16_t)0xFFFFu},                                // InitObj20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObj24, (uint16_t)0xFFFFu},                                // InitObj24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjRef, (uint16_t)0xFFFFu},                               // InitObjRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjAny, (uint16_t)0xFFFFu},                               // InitObjAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitObjAnyRef, (uint16_t)0xFFFFu},                            // InitObjAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObjI1, (uint16_t)0xFFFFu},                                  // CpObjI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObjI2, (uint16_t)0xFFFFu},                                  // CpObjI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObjI4, (uint16_t)0xFFFFu},                                  // CpObjI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObjI8, (uint16_t)0xFFFFu},                                  // CpObjI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObj12, (uint16_t)0xFFFFu},                                  // CpObj12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObj16, (uint16_t)0xFFFFu},                                  // CpObj16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObj20, (uint16_t)0xFFFFu},                                  // CpObj20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObj24, (uint16_t)0xFFFFu},                                  // CpObj24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObjRef, (uint16_t)0xFFFFu},                                 // CpObjRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObjAny, (uint16_t)0xFFFFu},                                 // CpObjAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpObjAnyRef, (uint16_t)0xFFFFu},                              // CpObjAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObjI1, (uint16_t)0xFFFFu},                                  // LdObjI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObjI2, (uint16_t)0xFFFFu},                                  // LdObjI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObjI4, (uint16_t)0xFFFFu},                                  // LdObjI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObjI8, (uint16_t)0xFFFFu},                                  // LdObjI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObj12, (uint16_t)0xFFFFu},                                  // LdObj12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObj16, (uint16_t)0xFFFFu},                                  // LdObj16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObj20, (uint16_t)0xFFFFu},                                  // LdObj20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObj24, (uint16_t)0xFFFFu},                                  // LdObj24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObjRef, (uint16_t)0xFFFFu},                                 // LdObjRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObjAny, (uint16_t)0xFFFFu},                                 // LdObjAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdObjAnyRef, (uint16_t)0xFFFFu},                              // LdObjAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StObjRef, (uint16_t)0xFFFFu},                                 // StObjRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StObjAny, (uint16_t)0xFFFFu},                                 // StObjAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StObjAnyRef, (uint16_t)0xFFFFu},                              // StObjAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CastClass, (uint16_t)0xFFFFu},                                // CastClass
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::IsInst, (uint16_t)0xFFFFu},                                   // IsInst
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Box, (uint16_t)0xFFFFu},                                      // Box
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Unbox, (uint16_t)0xFFFFu},                                    // Unbox
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::UnboxAny, (uint16_t)0xFFFFu},                                 // UnboxAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewArr, (uint16_t)0xFFFFu},                                   // NewArr
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdLen, (uint16_t)0xFFFFu},                                    // LdLen
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldelema, (uint16_t)0xFFFFu},                                  // Ldelema
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemaReadOnly, (uint16_t)0xFFFFu},                          // LdelemaReadOnly
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI1, (uint16_t)0xFFFFu},                                 // LdelemI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemU1, (uint16_t)0xFFFFu},                                 // LdelemU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI2, (uint16_t)0xFFFFu},                                 // LdelemI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemU2, (uint16_t)0xFFFFu},                                 // LdelemU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI4, (uint16_t)0xFFFFu},                                 // LdelemI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI8, (uint16_t)0xFFFFu},                                 // LdelemI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemR4, (uint16_t)0xFFFFu},                                 // LdelemR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemR8, (uint16_t)0xFFFFu},                                 // LdelemR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemRef, (uint16_t)0xFFFFu},                                // LdelemRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemRefWithCheck, (uint16_t)0xFFFFu},                       // LdelemRefWithCheck
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemAny, (uint16_t)0xFFFFu},                                // LdelemAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI1, (uint16_t)0xFFFFu},                                 // StelemI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI2, (uint16_t)0xFFFFu},                                 // StelemI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI4, (uint16_t)0xFFFFu},                                 // StelemI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI8, (uint16_t)0xFFFFu},                                 // StelemI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemR4, (uint16_t)0xFFFFu},                                 // StelemR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemR8, (uint16_t)0xFFFFu},                                 // StelemR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemRef, (uint16_t)0xFFFFu},                                // StelemRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemRefWithCheck, (uint16_t)0xFFFFu},                       // StelemRefWithCheck
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemAny, (uint16_t)0xFFFFu},                                // StelemAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemAnyRef, (uint16_t)0xFFFFu},                             // StelemAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemaIndexI8, (uint16_t)0xFFFFu},                           // LdelemaIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemaReadOnlyIndexI8, (uint16_t)0xFFFFu},                   // LdelemaReadOnlyIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI1IndexI8, (uint16_t)0xFFFFu},                          // LdelemI1IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemU1IndexI8, (uint16_t)0xFFFFu},                          // LdelemU1IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI2IndexI8, (uint16_t)0xFFFFu},                          // LdelemI2IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemU2IndexI8, (uint16_t)0xFFFFu},                          // LdelemU2IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI4IndexI8, (uint16_t)0xFFFFu},                          // LdelemI4IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemI8IndexI8, (uint16_t)0xFFFFu},                          // LdelemI8IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemR4IndexI8, (uint16_t)0xFFFFu},                          // LdelemR4IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemR8IndexI8, (uint16_t)0xFFFFu},                          // LdelemR8IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemRefIndexI8, (uint16_t)0xFFFFu},                         // LdelemRefIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemRefWithCheckIndexI8, (uint16_t)0xFFFFu},                // LdelemRefWithCheckIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdelemAnyIndexI8, (uint16_t)0xFFFFu},                         // LdelemAnyIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI1IndexI8, (uint16_t)0xFFFFu},                          // StelemI1IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI2IndexI8, (uint16_t)0xFFFFu},                          // StelemI2IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI4IndexI8, (uint16_t)0xFFFFu},                          // StelemI4IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemI8IndexI8, (uint16_t)0xFFFFu},                          // StelemI8IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemR4IndexI8, (uint16_t)0xFFFFu},                          // StelemR4IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemR8IndexI8, (uint16_t)0xFFFFu},                          // StelemR8IndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemRefIndexI8, (uint16_t)0xFFFFu},                         // StelemRefIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemRefWithCheckIndexI8, (uint16_t)0xFFFFu},                // StelemRefWithCheckIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemAnyIndexI8, (uint16_t)0xFFFFu},                         // StelemAnyIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StelemAnyRefIndexI8, (uint16_t)0xFFFFu},                      // StelemAnyRefIndexI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MkRefAny, (uint16_t)0xFFFFu},                                 // MkRefAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RefAnyVal, (uint16_t)0xFFFFu},                                // RefAnyVal
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RefAnyType, (uint16_t)0xFFFFu},                               // RefAnyType
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdToken, (uint16_t)0xFFFFu},                                  // LdToken
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CkfiniteR4, (uint16_t)0xFFFFu},                               // CkfiniteR4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CkfiniteR8, (uint16_t)0xFFFFu},                               // CkfiniteR8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LocAllocU4, (uint16_t)0xFFFFu},                               // LocAllocU4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LocAllocU8, (uint16_t)0xFFFFu},                               // LocAllocU8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitBlk, (uint16_t)0xFFFFu},                                  // InitBlk
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CpBlk, (uint16_t)0xFFFFu},                                    // CpBlk
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::MemoryBarrier, (uint16_t)0xFFFFu},                            // MemoryBarrier
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldftn, (uint16_t)0xFFFFu},                                    // Ldftn
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvirtftn, (uint16_t)0xFFFFu},                                // Ldvirtftn
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldI1, (uint16_t)0xFFFFu},                                  // LdfldI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldU1, (uint16_t)0xFFFFu},                                  // LdfldU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldI2, (uint16_t)0xFFFFu},                                  // LdfldI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldI2Unaligned, (uint16_t)0xFFFFu},                         // LdfldI2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldU2, (uint16_t)0xFFFFu},                                  // LdfldU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldU2Unaligned, (uint16_t)0xFFFFu},                         // LdfldU2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld8, (uint16_t)0xFFFFu},                                   // Ldfld8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld8Aligned, (uint16_t)0xFFFFu},                            // Ldfld8Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld12, (uint16_t)0xFFFFu},                                  // Ldfld12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld12Aligned, (uint16_t)0xFFFFu},                           // Ldfld12Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld16, (uint16_t)0xFFFFu},                                  // Ldfld16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld16Aligned, (uint16_t)0xFFFFu},                           // Ldfld16Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld20, (uint16_t)0xFFFFu},                                  // Ldfld20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld24, (uint16_t)0xFFFFu},                                  // Ldfld24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld28, (uint16_t)0xFFFFu},                                  // Ldfld28
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldfld32, (uint16_t)0xFFFFu},                                  // Ldfld32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldAny, (uint16_t)OpcodeEnum::LdfldAny_L},                  // LdfldAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldI1, (uint16_t)0xFFFFu},                                 // LdvfldI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldU1, (uint16_t)0xFFFFu},                                 // LdvfldU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldI2, (uint16_t)0xFFFFu},                                 // LdvfldI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldI2Unaligned, (uint16_t)0xFFFFu},                        // LdvfldI2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldU2, (uint16_t)0xFFFFu},                                 // LdvfldU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldU2Unaligned, (uint16_t)0xFFFFu},                        // LdvfldU2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldI4, (uint16_t)0xFFFFu},                                 // LdvfldI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldI8, (uint16_t)0xFFFFu},                                 // LdvfldI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld8, (uint16_t)0xFFFFu},                                  // Ldvfld8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld8Aligned, (uint16_t)0xFFFFu},                           // Ldvfld8Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld12, (uint16_t)0xFFFFu},                                 // Ldvfld12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld12Aligned, (uint16_t)0xFFFFu},                          // Ldvfld12Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld16, (uint16_t)0xFFFFu},                                 // Ldvfld16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld16Aligned, (uint16_t)0xFFFFu},                          // Ldvfld16Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld20, (uint16_t)0xFFFFu},                                 // Ldvfld20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld24, (uint16_t)0xFFFFu},                                 // Ldvfld24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld28, (uint16_t)0xFFFFu},                                 // Ldvfld28
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldvfld32, (uint16_t)0xFFFFu},                                 // Ldvfld32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldAny, (uint16_t)OpcodeEnum::LdvfldAny_L},                // LdvfldAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldflda, (uint16_t)OpcodeEnum::Ldflda_L},                      // Ldflda
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRefI1, (uint16_t)0xFFFFu},                            // LdfldRefRefI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRefU1, (uint16_t)0xFFFFu},                            // LdfldRefRefU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRefI2, (uint16_t)0xFFFFu},                            // LdfldRefRefI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRefU2, (uint16_t)0xFFFFu},                            // LdfldRefRefU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRefI4, (uint16_t)0xFFFFu},                            // LdfldRefRefI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRefI8, (uint16_t)0xFFFFu},                            // LdfldRefRefI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRef12, (uint16_t)0xFFFFu},                            // LdfldRefRef12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRef16, (uint16_t)0xFFFFu},                            // LdfldRefRef16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRef20, (uint16_t)0xFFFFu},                            // LdfldRefRef20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRef24, (uint16_t)0xFFFFu},                            // LdfldRefRef24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRef28, (uint16_t)0xFFFFu},                            // LdfldRefRef28
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefRef32, (uint16_t)0xFFFFu},                            // LdfldRefRef32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldRefLdflda, (uint16_t)0xFFFFu},                           // LdfldRefLdflda
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRefI1, (uint16_t)0xFFFFu},                              // LdvfldRefI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRefU1, (uint16_t)0xFFFFu},                              // LdvfldRefU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRefI2, (uint16_t)0xFFFFu},                              // LdvfldRefI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRefU2, (uint16_t)0xFFFFu},                              // LdvfldRefU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRefI4, (uint16_t)0xFFFFu},                              // LdvfldRefI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRefI8, (uint16_t)0xFFFFu},                              // LdvfldRefI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRef12, (uint16_t)0xFFFFu},                              // LdvfldRef12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRef16, (uint16_t)0xFFFFu},                              // LdvfldRef16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRef20, (uint16_t)0xFFFFu},                              // LdvfldRef20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRef24, (uint16_t)0xFFFFu},                              // LdvfldRef24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRef28, (uint16_t)0xFFFFu},                              // LdvfldRef28
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldRef32, (uint16_t)0xFFFFu},                              // LdvfldRef32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldI1, (uint16_t)0xFFFFu},                                  // StfldI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldI2, (uint16_t)0xFFFFu},                                  // StfldI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldI2Unaligned, (uint16_t)0xFFFFu},                         // StfldI2Unaligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldI8, (uint16_t)0xFFFFu},                                  // StfldI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld8, (uint16_t)0xFFFFu},                                   // Stfld8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld8Aligned, (uint16_t)0xFFFFu},                            // Stfld8Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld12, (uint16_t)0xFFFFu},                                  // Stfld12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld12Aligned, (uint16_t)0xFFFFu},                           // Stfld12Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld16, (uint16_t)0xFFFFu},                                  // Stfld16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld16Aligned, (uint16_t)0xFFFFu},                           // Stfld16Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld20, (uint16_t)0xFFFFu},                                  // Stfld20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld24, (uint16_t)0xFFFFu},                                  // Stfld24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld28, (uint16_t)0xFFFFu},                                  // Stfld28
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stfld32, (uint16_t)0xFFFFu},                                  // Stfld32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldAny, (uint16_t)OpcodeEnum::StfldAny_L},                  // StfldAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldAnyRef, (uint16_t)OpcodeEnum::StfldAnyRef_L},            // StfldAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldI1, (uint16_t)0xFFFFu},                                 // LdsfldI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldU1, (uint16_t)0xFFFFu},                                 // LdsfldU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldI2, (uint16_t)0xFFFFu},                                 // LdsfldI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldU2, (uint16_t)0xFFFFu},                                 // LdsfldU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldI4, (uint16_t)0xFFFFu},                                 // LdsfldI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldI8, (uint16_t)0xFFFFu},                                 // LdsfldI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldsfld8, (uint16_t)0xFFFFu},                                  // Ldsfld8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldsfld8Aligned, (uint16_t)0xFFFFu},                           // Ldsfld8Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldsfld12, (uint16_t)0xFFFFu},                                 // Ldsfld12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldsfld12Aligned, (uint16_t)0xFFFFu},                          // Ldsfld12Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldsfld16, (uint16_t)0xFFFFu},                                 // Ldsfld16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldsfld16Aligned, (uint16_t)0xFFFFu},                          // Ldsfld16Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldAny, (uint16_t)0xFFFFu},                                // LdsfldAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldsflda, (uint16_t)0xFFFFu},                                  // Ldsflda
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldRvaData, (uint16_t)0xFFFFu},                            // LdsfldRvaData
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldI1, (uint16_t)0xFFFFu},                                 // StsfldI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldI2, (uint16_t)0xFFFFu},                                 // StsfldI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldI4, (uint16_t)0xFFFFu},                                 // StsfldI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldI8, (uint16_t)0xFFFFu},                                 // StsfldI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stsfld8, (uint16_t)0xFFFFu},                                  // Stsfld8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stsfld8Aligned, (uint16_t)0xFFFFu},                           // Stsfld8Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stsfld12, (uint16_t)0xFFFFu},                                 // Stsfld12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stsfld12Aligned, (uint16_t)0xFFFFu},                          // Stsfld12Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stsfld16, (uint16_t)0xFFFFu},                                 // Stsfld16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Stsfld16Aligned, (uint16_t)0xFFFFu},                          // Stsfld16Aligned
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldRef, (uint16_t)0xFFFFu},                                // StsfldRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldAny, (uint16_t)0xFFFFu},                                // StsfldAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldAnyRef, (uint16_t)0xFFFFu},                             // StsfldAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldThreadStaticI1, (uint16_t)0xFFFFu},                     // LdsfldThreadStaticI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldThreadStaticU1, (uint16_t)0xFFFFu},                     // LdsfldThreadStaticU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldThreadStaticI2, (uint16_t)0xFFFFu},                     // LdsfldThreadStaticI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldThreadStaticU2, (uint16_t)0xFFFFu},                     // LdsfldThreadStaticU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldThreadStaticI4, (uint16_t)0xFFFFu},                     // LdsfldThreadStaticI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldThreadStaticI8, (uint16_t)0xFFFFu},                     // LdsfldThreadStaticI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldThreadStaticAny, (uint16_t)0xFFFFu},                    // LdsfldThreadStaticAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldaThreadStatic, (uint16_t)0xFFFFu},                      // LdsfldaThreadStatic
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldThreadStaticI1, (uint16_t)0xFFFFu},                     // StsfldThreadStaticI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldThreadStaticI2, (uint16_t)0xFFFFu},                     // StsfldThreadStaticI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldThreadStaticI4, (uint16_t)0xFFFFu},                     // StsfldThreadStaticI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldThreadStaticI8, (uint16_t)0xFFFFu},                     // StsfldThreadStaticI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldThreadStaticRef, (uint16_t)0xFFFFu},                    // StsfldThreadStaticRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldThreadStaticAny, (uint16_t)0xFFFFu},                    // StsfldThreadStaticAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldThreadStaticAnyRef, (uint16_t)0xFFFFu},                 // StsfldThreadStaticAnyRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RetI1, (uint16_t)0xFFFFu},                                    // RetI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RetI2, (uint16_t)0xFFFFu},                                    // RetI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ret12, (uint16_t)0xFFFFu},                                    // Ret12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ret16, (uint16_t)0xFFFFu},                                    // Ret16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ret20, (uint16_t)0xFFFFu},                                    // Ret20
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ret24, (uint16_t)0xFFFFu},                                    // Ret24
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ret28, (uint16_t)0xFFFFu},                                    // Ret28
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ret32, (uint16_t)0xFFFFu},                                    // Ret32
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::RetAny, (uint16_t)0xFFFFu},                                   // RetAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNativeInstance_void, (uint16_t)0xFFFFu},                  // CallNativeInstance_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNativeStatic_void, (uint16_t)0xFFFFu},                    // CallNativeStatic_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNativeInstance_ret, (uint16_t)0xFFFFu},                   // CallNativeInstance_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNativeStatic_ret, (uint16_t)0xFFFFu},                     // CallNativeStatic_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNativeInstance_ret_expand, (uint16_t)0xFFFFu},            // CallNativeInstance_ret_expand
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNativeStatic_ret_expand, (uint16_t)0xFFFFu},              // CallNativeStatic_ret_expand
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallVirt_void, (uint16_t)0xFFFFu},                            // CallVirt_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallVirt_ret, (uint16_t)0xFFFFu},                             // CallVirt_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallVirt_ret_expand, (uint16_t)0xFFFFu},                      // CallVirt_ret_expand
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallVirtInterp_void, (uint16_t)0xFFFFu},                      // CallVirtInterp_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallVirtInterp_ret, (uint16_t)0xFFFFu},                       // CallVirtInterp_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallVirtInterp_ret_expand, (uint16_t)0xFFFFu},                // CallVirtInterp_ret_expand
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterpVirtFast_void, (uint16_t)0xFFFFu},                  // CallInterpVirtFast_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterpVirtFast_ret, (uint16_t)0xFFFFu},                   // CallInterpVirtFast_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallDelegateInvoke_void, (uint16_t)0xFFFFu},                  // CallDelegateInvoke_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallDelegateInvoke_ret, (uint16_t)0xFFFFu},                   // CallDelegateInvoke_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallDelegateInvoke_ret_expand, (uint16_t)0xFFFFu},            // CallDelegateInvoke_ret_expand
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallDelegateBeginInvoke, (uint16_t)0xFFFFu},                  // CallDelegateBeginInvoke
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallDelegateEndInvoke_void, (uint16_t)0xFFFFu},               // CallDelegateEndInvoke_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallDelegateEndInvoke_ret, (uint16_t)0xFFFFu},                // CallDelegateEndInvoke_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallPInvoke_void, (uint16_t)0xFFFFu},                         // CallPInvoke_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallPInvoke_ret, (uint16_t)0xFFFFu},                          // CallPInvoke_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallPInvoke_ret_expand, (uint16_t)0xFFFFu},                   // CallPInvoke_ret_expand
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInd_void, (uint16_t)0xFFFFu},                             // CallInd_void
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInd_ret, (uint16_t)0xFFFFu},                              // CallInd_ret
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInd_ret_expand, (uint16_t)0xFFFFu},                       // CallInd_ret_expand
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::BoxRefInplace, (uint16_t)0xFFFFu},                            // BoxRefInplace
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewObjInterp, (uint16_t)0xFFFFu},                             // NewObjInterp
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewValueTypeInterp, (uint16_t)0xFFFFu},                       // NewValueTypeInterp
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::AllocObjectForCtor, (uint16_t)0xFFFFu},                       // AllocObjectForCtor
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::InitValueTypeForCtor, (uint16_t)0xFFFFu},                     // InitValueTypeForCtor
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewObjAot, (uint16_t)0xFFFFu},                                // NewObjAot
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewValueTypeAot, (uint16_t)0xFFFFu},                          // NewValueTypeAot
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Throw, (uint16_t)0xFFFFu},                                    // Throw
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Rethrow, (uint16_t)0xFFFFu},                                  // Rethrow
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LeaveTryWithFinally, (uint16_t)0xFFFFu},                      // LeaveTryWithFinally
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LeaveCatchWithFinally, (uint16_t)0xFFFFu},                    // LeaveCatchWithFinally
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LeaveCatchWithoutFinally, (uint16_t)0xFFFFu},                 // LeaveCatchWithoutFinally
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::EndFilter, (uint16_t)0xFFFFu},                                // EndFilter
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::EndFinally, (uint16_t)0xFFFFu},                               // EndFinally
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::EndFault, (uint16_t)0xFFFFu},                                 // EndFault
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewDelegateFast, (uint16_t)0xFFFFu},                          // NewDelegateFast
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewDelegateSlow, (uint16_t)0xFFFFu},                          // NewDelegateSlow
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNullableCtor, (uint16_t)0xFFFFu},                         // CallNullableCtor
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNullableGetValueOrDefault, (uint16_t)0xFFFFu},            // CallNullableGetValueOrDefault
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNullableGetValue, (uint16_t)0xFFFFu},                     // CallNullableGetValue
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallNullableHasValue, (uint16_t)0xFFFFu},                     // CallNullableHasValue
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallArrayGetGenericValueImpl, (uint16_t)0xFFFFu},             // CallArrayGetGenericValueImpl
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallArraySetGenericValueImpl, (uint16_t)0xFFFFu},             // CallArraySetGenericValueImpl
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterlockedCompareExchangeI4, (uint16_t)0xFFFFu},         // CallInterlockedCompareExchangeI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterlockedCompareExchangeI8, (uint16_t)0xFFFFu},         // CallInterlockedCompareExchangeI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterlockedCompareExchangeRef, (uint16_t)0xFFFFu},        // CallInterlockedCompareExchangeRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterlockedExchangeI4, (uint16_t)0xFFFFu},                // CallInterlockedExchangeI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterlockedExchangeI8, (uint16_t)0xFFFFu},                // CallInterlockedExchangeI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallInterlockedExchangeRef, (uint16_t)0xFFFFu},               // CallInterlockedExchangeRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallJitHelpersUnsafeEnumCastI4, (uint16_t)0xFFFFu},           // CallJitHelpersUnsafeEnumCastI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallJitHelpersUnsafeEnumCastI8, (uint16_t)0xFFFFu},           // CallJitHelpersUnsafeEnumCastI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallAssemblyGetExecutingAssembly, (uint16_t)0xFFFFu},         // CallAssemblyGetExecutingAssembly
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallMethodBaseGetCurrentMethod, (uint16_t)0xFFFFu},           // CallMethodBaseGetCurrentMethod
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallUnityEngineVector2Ctor2, (uint16_t)0xFFFFu},              // CallUnityEngineVector2Ctor2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallUnityEngineVector3Ctor2, (uint16_t)0xFFFFu},              // CallUnityEngineVector3Ctor2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallUnityEngineVector3Ctor3, (uint16_t)0xFFFFu},              // CallUnityEngineVector3Ctor3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallUnityEngineVector4Ctor2, (uint16_t)0xFFFFu},              // CallUnityEngineVector4Ctor2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallUnityEngineVector4Ctor3, (uint16_t)0xFFFFu},              // CallUnityEngineVector4Ctor3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallUnityEngineVector4Ctor4, (uint16_t)0xFFFFu},              // CallUnityEngineVector4Ctor4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallActivatorCreateInstanceValueType, (uint16_t)0xFFFFu},     // CallActivatorCreateInstanceValueType
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallActivatorCreateInstanceReferenceType, (uint16_t)0xFFFFu}, // CallActivatorCreateInstanceReferenceType
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGetEnumLongHashCode, (uint16_t)0xFFFFu},                  // CallGetEnumLongHashCode
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewStringCharArray, (uint16_t)0xFFFFu},                       // NewStringCharArray
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewStringRepeatChar, (uint16_t)0xFFFFu},                      // NewStringRepeatChar
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewStringCharArrayRange, (uint16_t)0xFFFFu},                  // NewStringCharArrayRange
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewNullable, (uint16_t)0xFFFFu},                              // NewNullable
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewMdArrayLengths, (uint16_t)0xFFFFu},                        // NewMdArrayLengths
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewMdArrayLengthsBounds, (uint16_t)0xFFFFu},                  // NewMdArrayLengthsBounds
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewSystemObject, (uint16_t)0xFFFFu},                          // NewSystemObject
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewVector2, (uint16_t)0xFFFFu},                               // NewVector2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewVector3_2, (uint16_t)0xFFFFu},                             // NewVector3_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewVector3_3, (uint16_t)0xFFFFu},                             // NewVector3_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewVector4_2, (uint16_t)0xFFFFu},                             // NewVector4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewVector4_3, (uint16_t)0xFFFFu},                             // NewVector4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::NewVector4_4, (uint16_t)0xFFFFu},                             // NewVector4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementI1, (uint16_t)0xFFFFu},                      // GetMdArrayElementI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementU1, (uint16_t)0xFFFFu},                      // GetMdArrayElementU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementI2, (uint16_t)0xFFFFu},                      // GetMdArrayElementI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementU2, (uint16_t)0xFFFFu},                      // GetMdArrayElementU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementI4, (uint16_t)0xFFFFu},                      // GetMdArrayElementI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementI8, (uint16_t)0xFFFFu},                      // GetMdArrayElementI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementN, (uint16_t)0xFFFFu},                       // GetMdArrayElementN
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::GetMdArrayElementAddress, (uint16_t)0xFFFFu},                 // GetMdArrayElementAddress
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementI1, (uint16_t)0xFFFFu},                      // SetMdArrayElementI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementU1, (uint16_t)0xFFFFu},                      // SetMdArrayElementU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementI2, (uint16_t)0xFFFFu},                      // SetMdArrayElementI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementU2, (uint16_t)0xFFFFu},                      // SetMdArrayElementU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementI4, (uint16_t)0xFFFFu},                      // SetMdArrayElementI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementI8, (uint16_t)0xFFFFu},                      // SetMdArrayElementI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementRef, (uint16_t)0xFFFFu},                     // SetMdArrayElementRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementN, (uint16_t)0xFFFFu},                       // SetMdArrayElementN
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::SetMdArrayElementWriteBarrierN, (uint16_t)0xFFFFu},           // SetMdArrayElementWriteBarrierN
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdfldAny, (uint16_t)OpcodeEnum::LdfldAny_L},                  // LdfldAny_L
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdvfldAny, (uint16_t)OpcodeEnum::LdvfldAny_L},                // LdvfldAny_L
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::Ldflda, (uint16_t)OpcodeEnum::Ldflda_L},                      // Ldflda_L
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldRef, (uint16_t)OpcodeEnum::StfldRef_L},                  // StfldRef_L
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldAny, (uint16_t)OpcodeEnum::StfldAny_L},                  // StfldAny_L
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StfldAnyRef, (uint16_t)OpcodeEnum::StfldAnyRef_L},            // StfldAnyRef_L
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_0, (uint16_t)0xFFFFu},                    // CallGeneralStatic_v_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i1_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_i1_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u1_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_u1_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i2_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_i2_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u2_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_u2_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i4_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_i4_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i8_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_i8_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f4_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_f4_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f8_0, (uint16_t)0xFFFFu},                   // CallGeneralStatic_f8_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i1_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i1_i1_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_i1_i1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i1_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i1_i1_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_i1_i1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i1_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i1_i1_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_i1_i1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i1_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i1_i1_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_i1_i1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u1_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u1_u1_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_u1_u1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u1_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u1_u1_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_u1_u1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u1_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u1_u1_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_u1_u1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u1_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u1_u1_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_u1_u1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i2_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i2_i2_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_i2_i2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i2_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i2_i2_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_i2_i2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i2_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i2_i2_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_i2_i2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i2_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i2_i2_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_i2_i2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u2_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u2_u2_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_u2_u2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u2_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u2_u2_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_u2_u2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u2_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u2_u2_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_u2_u2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_u2_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_u2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_u2_u2_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_u2_u2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i4_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i4_i4_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_i4_i4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i4_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i4_i4_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_i4_i4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i4_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i4_i4_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_i4_i4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i4_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i4_i4_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_i4_i4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i8_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i8_i8_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_i8_i8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i8_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i8_i8_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_i8_i8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i8_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i8_i8_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_i8_i8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_i8_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_i8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_i8_i8_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_i8_i8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f4_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f4_f4_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_f4_f4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f4_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f4_f4_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_f4_f4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f4_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f4_f4_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_f4_f4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f4_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f4_f4_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_f4_f4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f8_1, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f8_f8_1, (uint16_t)0xFFFFu},                // CallGeneralStatic_f8_f8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f8_2, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f8_f8_2, (uint16_t)0xFFFFu},                // CallGeneralStatic_f8_f8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f8_3, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f8_f8_3, (uint16_t)0xFFFFu},                // CallGeneralStatic_f8_f8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_v_f8_4, (uint16_t)0xFFFFu},                 // CallGeneralStatic_v_f8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralStatic_f8_f8_4, (uint16_t)0xFFFFu},                // CallGeneralStatic_f8_f8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_0, (uint16_t)0xFFFFu},                  // CallGeneralInstance_v_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i1_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_i1_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u1_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_u1_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i2_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_i2_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u2_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_u2_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i4_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_i4_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i8_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_i8_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f4_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_f4_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f8_0, (uint16_t)0xFFFFu},                 // CallGeneralInstance_f8_0
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i1_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i1_i1_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_i1_i1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i1_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i1_i1_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_i1_i1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i1_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i1_i1_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_i1_i1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i1_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i1_i1_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_i1_i1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u1_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u1_u1_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_u1_u1_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u1_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u1_u1_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_u1_u1_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u1_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u1_u1_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_u1_u1_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u1_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u1_u1_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_u1_u1_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i2_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i2_i2_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_i2_i2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i2_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i2_i2_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_i2_i2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i2_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i2_i2_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_i2_i2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i2_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i2_i2_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_i2_i2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u2_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u2_u2_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_u2_u2_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u2_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u2_u2_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_u2_u2_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u2_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u2_u2_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_u2_u2_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_u2_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_u2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_u2_u2_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_u2_u2_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i4_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i4_i4_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_i4_i4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i4_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i4_i4_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_i4_i4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i4_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i4_i4_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_i4_i4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i4_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i4_i4_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_i4_i4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i8_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i8_i8_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_i8_i8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i8_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i8_i8_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_i8_i8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i8_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i8_i8_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_i8_i8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_i8_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_i8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_i8_i8_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_i8_i8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f4_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f4_f4_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_f4_f4_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f4_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f4_f4_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_f4_f4_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f4_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f4_f4_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_f4_f4_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f4_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f4_f4_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_f4_f4_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f8_1, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f8_f8_1, (uint16_t)0xFFFFu},              // CallGeneralInstance_f8_f8_1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f8_2, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f8_f8_2, (uint16_t)0xFFFFu},              // CallGeneralInstance_f8_f8_2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f8_3, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f8_f8_3, (uint16_t)0xFFFFu},              // CallGeneralInstance_f8_f8_3
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_v_f8_4, (uint16_t)0xFFFFu},               // CallGeneralInstance_v_f8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::CallGeneralInstance_f8_f8_4, (uint16_t)0xFFFFu},              // CallGeneralInstance_f8_f8_4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirectI1, (uint16_t)0xFFFFu},                           // LdsfldDirectI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirectU1, (uint16_t)0xFFFFu},                           // LdsfldDirectU1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirectI2, (uint16_t)0xFFFFu},                           // LdsfldDirectI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirectU2, (uint16_t)0xFFFFu},                           // LdsfldDirectU2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirectI4, (uint16_t)0xFFFFu},                           // LdsfldDirectI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirectI8, (uint16_t)0xFFFFu},                           // LdsfldDirectI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirect8, (uint16_t)0xFFFFu},                            // LdsfldDirect8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirect12, (uint16_t)0xFFFFu},                           // LdsfldDirect12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirect16, (uint16_t)0xFFFFu},                           // LdsfldDirect16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldaDirect, (uint16_t)0xFFFFu},                            // LdsfldaDirect
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::LdsfldDirectAny, (uint16_t)0xFFFFu},                          // LdsfldDirectAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirectI1, (uint16_t)0xFFFFu},                           // StsfldDirectI1
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirectI2, (uint16_t)0xFFFFu},                           // StsfldDirectI2
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirectI4, (uint16_t)0xFFFFu},                           // StsfldDirectI4
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirectI8, (uint16_t)0xFFFFu},                           // StsfldDirectI8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirectRef, (uint16_t)0xFFFFu},                          // StsfldDirectRef
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirect8, (uint16_t)0xFFFFu},                            // StsfldDirect8
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirect12, (uint16_t)0xFFFFu},                           // StsfldDirect12
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirect16, (uint16_t)0xFFFFu},                           // StsfldDirect16
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirectAny, (uint16_t)0xFFFFu},                          // StsfldDirectAny
    {(uint16_t)0xFFFFu, (uint16_t)OpcodeEnum::StsfldDirectAnyRef, (uint16_t)0xFFFFu},                       // StsfldDirectAnyRef

    //!!!}}OPCODE_VARIANT_INFOS
};

void WriteInstructionToBytes(uint32_t* instWords, const InstructionData* instData)
{
    switch (instData->GetOpcode())
    {
        //!!!{{WRITE_INSTRUCTION_TO_BYTES
    case OpcodeEnum::LdLocI4:
    {
        LdLocI4* inst = (LdLocI4*)instWords;
        inst->__opcode = (OpcodeEnum)0;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLocI8:
    {
        LdLocI8* inst = (LdLocI8*)instWords;
        inst->__opcode = (OpcodeEnum)1;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdNull:
    {
        LdNull* inst = (LdNull*)instWords;
        inst->__opcode = (OpcodeEnum)2;
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdcI4I1:
    {
        LdcI4I1* inst = (LdcI4I1*)instWords;
        inst->__opcode = (OpcodeEnum)3;
        inst->value = (int8_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdcI4I2:
    {
        LdcI4I2* inst = (LdcI4I2*)instWords;
        inst->__opcode = (OpcodeEnum)4;
        inst->value = (int16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdcI4I4:
    {
        LdcI4I4* inst = (LdcI4I4*)instWords;
        inst->__opcode = (OpcodeEnum)5;
        inst->value = (int32_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::Br:
    {
        Br* inst = (Br*)instWords;
        inst->__opcode = (OpcodeEnum)6;
        inst->target = (int32_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::BrTrueI4:
    {
        BrTrueI4* inst = (BrTrueI4*)instWords;
        inst->__opcode = (OpcodeEnum)7;
        inst->condition = (uint16_t)instData->GetArg(0).GetU32();
        inst->target = (int32_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::BrFalseI4:
    {
        BrFalseI4* inst = (BrFalseI4*)instWords;
        inst->__opcode = (OpcodeEnum)8;
        inst->condition = (uint16_t)instData->GetArg(0).GetU32();
        inst->target = (int32_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::AddI4:
    {
        AddI4* inst = (AddI4*)instWords;
        inst->__opcode = (OpcodeEnum)9;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubI4:
    {
        SubI4* inst = (SubI4*)instWords;
        inst->__opcode = (OpcodeEnum)10;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulI4:
    {
        MulI4* inst = (MulI4*)instWords;
        inst->__opcode = (OpcodeEnum)11;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldI4:
    {
        LdfldI4* inst = (LdfldI4*)instWords;
        inst->__opcode = (OpcodeEnum)12;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldI8:
    {
        LdfldI8* inst = (LdfldI8*)instWords;
        inst->__opcode = (OpcodeEnum)13;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldI4:
    {
        StfldI4* inst = (StfldI4*)instWords;
        inst->__opcode = (OpcodeEnum)14;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldRef:
    {
        StfldRef* inst = (StfldRef*)instWords;
        inst->__opcode = (OpcodeEnum)15;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RetVoid:
    {
        RetVoid* inst = (RetVoid*)instWords;
        inst->__opcode = (OpcodeEnum)16;
        break;
    }
    case OpcodeEnum::RetI4:
    {
        RetI4* inst = (RetI4*)instWords;
        inst->__opcode = (OpcodeEnum)17;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::RetI8:
    {
        RetI8* inst = (RetI8*)instWords;
        inst->__opcode = (OpcodeEnum)18;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::CallInterp_void:
    {
        CallInterp_void* inst = (CallInterp_void*)instWords;
        inst->__opcode = (OpcodeEnum)19;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->frame_base = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallInterp_ret:
    {
        CallInterp_ret* inst = (CallInterp_ret*)instWords;
        inst->__opcode = (OpcodeEnum)20;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->frame_base = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Nop:
    {
        Nop* inst = (Nop*)instWords;
        inst->__opcode = (OpcodeEnum)21;
        break;
    }
    case OpcodeEnum::InitLocals1:
    {
        InitLocals1* inst = (InitLocals1*)instWords;
        inst->__opcode = (OpcodeEnum)22;
        inst->offset = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitLocals2:
    {
        InitLocals2* inst = (InitLocals2*)instWords;
        inst->__opcode = (OpcodeEnum)23;
        inst->offset = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitLocals3:
    {
        InitLocals3* inst = (InitLocals3*)instWords;
        inst->__opcode = (OpcodeEnum)24;
        inst->offset = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitLocals4:
    {
        InitLocals4* inst = (InitLocals4*)instWords;
        inst->__opcode = (OpcodeEnum)25;
        inst->offset = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitLocals:
    {
        InitLocals* inst = (InitLocals*)instWords;
        inst->__opcode = (OpcodeEnum)26;
        inst->offset = (uint16_t)instData->GetArg(0).GetU32();
        inst->size = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::Arglist:
    {
        Arglist* inst = (Arglist*)instWords;
        inst->__opcode = (OpcodeEnum)27;
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLocI1:
    {
        LdLocI1* inst = (LdLocI1*)instWords;
        inst->__opcode = (OpcodeEnum)28;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLocU1:
    {
        LdLocU1* inst = (LdLocU1*)instWords;
        inst->__opcode = (OpcodeEnum)29;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLocI2:
    {
        LdLocI2* inst = (LdLocI2*)instWords;
        inst->__opcode = (OpcodeEnum)30;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLocU2:
    {
        LdLocU2* inst = (LdLocU2*)instWords;
        inst->__opcode = (OpcodeEnum)31;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLoc16:
    {
        LdLoc16* inst = (LdLoc16*)instWords;
        inst->__opcode = (OpcodeEnum)32;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLoc24:
    {
        LdLoc24* inst = (LdLoc24*)instWords;
        inst->__opcode = (OpcodeEnum)33;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLoc32:
    {
        LdLoc32* inst = (LdLoc32*)instWords;
        inst->__opcode = (OpcodeEnum)34;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdLocAny:
    {
        LdLocAny* inst = (LdLocAny*)instWords;
        inst->__opcode = (OpcodeEnum)35;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdLoca:
    {
        LdLoca* inst = (LdLoca*)instWords;
        inst->__opcode = (OpcodeEnum)36;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLocI1:
    {
        StLocI1* inst = (StLocI1*)instWords;
        inst->__opcode = (OpcodeEnum)37;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLocI2:
    {
        StLocI2* inst = (StLocI2*)instWords;
        inst->__opcode = (OpcodeEnum)38;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLocI4:
    {
        StLocI4* inst = (StLocI4*)instWords;
        inst->__opcode = (OpcodeEnum)39;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLocI8:
    {
        StLocI8* inst = (StLocI8*)instWords;
        inst->__opcode = (OpcodeEnum)40;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLoc16:
    {
        StLoc16* inst = (StLoc16*)instWords;
        inst->__opcode = (OpcodeEnum)41;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLoc24:
    {
        StLoc24* inst = (StLoc24*)instWords;
        inst->__opcode = (OpcodeEnum)42;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLoc32:
    {
        StLoc32* inst = (StLoc32*)instWords;
        inst->__opcode = (OpcodeEnum)43;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StLocAny:
    {
        StLocAny* inst = (StLocAny*)instWords;
        inst->__opcode = (OpcodeEnum)44;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdcI8I1:
    {
        LdcI8I1* inst = (LdcI8I1*)instWords;
        inst->__opcode = (OpcodeEnum)45;
        inst->value = (int8_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdcI8I2:
    {
        LdcI8I2* inst = (LdcI8I2*)instWords;
        inst->__opcode = (OpcodeEnum)46;
        inst->value = (int16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdcI8I4:
    {
        LdcI8I4* inst = (LdcI8I4*)instWords;
        inst->__opcode = (OpcodeEnum)47;
        inst->value = (int32_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdcI8I8:
    {
        LdcI8I8* inst = (LdcI8I8*)instWords;
        inst->__opcode = (OpcodeEnum)48;
        inst->value_lo = instData->GetArg(0).GetU32();
        inst->value_hi = instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StcI4:
    {
        StcI4* inst = (StcI4*)instWords;
        inst->__opcode = (OpcodeEnum)49;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (int32_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StcI8:
    {
        StcI8* inst = (StcI8*)instWords;
        inst->__opcode = (OpcodeEnum)50;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->value_lo = instData->GetArg(1).GetU32();
        inst->value_hi = instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StcI4I1:
    {
        StcI4I1* inst = (StcI4I1*)instWords;
        inst->__opcode = (OpcodeEnum)51;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (int8_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StcI4I2:
    {
        StcI4I2* inst = (StcI4I2*)instWords;
        inst->__opcode = (OpcodeEnum)52;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (int16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StcI8I1:
    {
        StcI8I1* inst = (StcI8I1*)instWords;
        inst->__opcode = (OpcodeEnum)53;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (int8_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StcI8I2:
    {
        StcI8I2* inst = (StcI8I2*)instWords;
        inst->__opcode = (OpcodeEnum)54;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (int16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdStr:
    {
        LdStr* inst = (LdStr*)instWords;
        inst->__opcode = (OpcodeEnum)55;
        inst->str_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::BrTrueI8:
    {
        BrTrueI8* inst = (BrTrueI8*)instWords;
        inst->__opcode = (OpcodeEnum)56;
        inst->condition = (uint16_t)instData->GetArg(0).GetU32();
        inst->target = (int32_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::BrFalseI8:
    {
        BrFalseI8* inst = (BrFalseI8*)instWords;
        inst->__opcode = (OpcodeEnum)57;
        inst->condition = (uint16_t)instData->GetArg(0).GetU32();
        inst->target = (int32_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::BeqI4:
    {
        BeqI4* inst = (BeqI4*)instWords;
        inst->__opcode = (OpcodeEnum)58;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BeqI8:
    {
        BeqI8* inst = (BeqI8*)instWords;
        inst->__opcode = (OpcodeEnum)59;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BeqR4:
    {
        BeqR4* inst = (BeqR4*)instWords;
        inst->__opcode = (OpcodeEnum)60;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BeqR8:
    {
        BeqR8* inst = (BeqR8*)instWords;
        inst->__opcode = (OpcodeEnum)61;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeI4:
    {
        BgeI4* inst = (BgeI4*)instWords;
        inst->__opcode = (OpcodeEnum)62;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeI8:
    {
        BgeI8* inst = (BgeI8*)instWords;
        inst->__opcode = (OpcodeEnum)63;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeR4:
    {
        BgeR4* inst = (BgeR4*)instWords;
        inst->__opcode = (OpcodeEnum)64;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeR8:
    {
        BgeR8* inst = (BgeR8*)instWords;
        inst->__opcode = (OpcodeEnum)65;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtI4:
    {
        BgtI4* inst = (BgtI4*)instWords;
        inst->__opcode = (OpcodeEnum)66;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtI8:
    {
        BgtI8* inst = (BgtI8*)instWords;
        inst->__opcode = (OpcodeEnum)67;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtR4:
    {
        BgtR4* inst = (BgtR4*)instWords;
        inst->__opcode = (OpcodeEnum)68;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtR8:
    {
        BgtR8* inst = (BgtR8*)instWords;
        inst->__opcode = (OpcodeEnum)69;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleI4:
    {
        BleI4* inst = (BleI4*)instWords;
        inst->__opcode = (OpcodeEnum)70;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleI8:
    {
        BleI8* inst = (BleI8*)instWords;
        inst->__opcode = (OpcodeEnum)71;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleR4:
    {
        BleR4* inst = (BleR4*)instWords;
        inst->__opcode = (OpcodeEnum)72;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleR8:
    {
        BleR8* inst = (BleR8*)instWords;
        inst->__opcode = (OpcodeEnum)73;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltI4:
    {
        BltI4* inst = (BltI4*)instWords;
        inst->__opcode = (OpcodeEnum)74;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltI8:
    {
        BltI8* inst = (BltI8*)instWords;
        inst->__opcode = (OpcodeEnum)75;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltR4:
    {
        BltR4* inst = (BltR4*)instWords;
        inst->__opcode = (OpcodeEnum)76;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltR8:
    {
        BltR8* inst = (BltR8*)instWords;
        inst->__opcode = (OpcodeEnum)77;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BneUnI4:
    {
        BneUnI4* inst = (BneUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)78;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BneUnI8:
    {
        BneUnI8* inst = (BneUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)79;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BneUnR4:
    {
        BneUnR4* inst = (BneUnR4*)instWords;
        inst->__opcode = (OpcodeEnum)80;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BneUnR8:
    {
        BneUnR8* inst = (BneUnR8*)instWords;
        inst->__opcode = (OpcodeEnum)81;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnI4:
    {
        BgeUnI4* inst = (BgeUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)82;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnI8:
    {
        BgeUnI8* inst = (BgeUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)83;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnR4:
    {
        BgeUnR4* inst = (BgeUnR4*)instWords;
        inst->__opcode = (OpcodeEnum)84;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnR8:
    {
        BgeUnR8* inst = (BgeUnR8*)instWords;
        inst->__opcode = (OpcodeEnum)85;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnI4:
    {
        BgtUnI4* inst = (BgtUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)86;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnI8:
    {
        BgtUnI8* inst = (BgtUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)87;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnR4:
    {
        BgtUnR4* inst = (BgtUnR4*)instWords;
        inst->__opcode = (OpcodeEnum)88;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnR8:
    {
        BgtUnR8* inst = (BgtUnR8*)instWords;
        inst->__opcode = (OpcodeEnum)89;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleUnI4:
    {
        BleUnI4* inst = (BleUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)90;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleUnI8:
    {
        BleUnI8* inst = (BleUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)91;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleUnR4:
    {
        BleUnR4* inst = (BleUnR4*)instWords;
        inst->__opcode = (OpcodeEnum)92;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleUnR8:
    {
        BleUnR8* inst = (BleUnR8*)instWords;
        inst->__opcode = (OpcodeEnum)93;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltUnI4:
    {
        BltUnI4* inst = (BltUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)94;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltUnI8:
    {
        BltUnI8* inst = (BltUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)95;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltUnR4:
    {
        BltUnR4* inst = (BltUnR4*)instWords;
        inst->__opcode = (OpcodeEnum)96;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltUnR8:
    {
        BltUnR8* inst = (BltUnR8*)instWords;
        inst->__opcode = (OpcodeEnum)97;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Switch:
    {
        Switch* inst = (Switch*)instWords;
        inst->__opcode = (OpcodeEnum)98;
        inst->index = (uint16_t)instData->GetArg(0).GetU32();
        inst->targets = instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndI1:
    {
        LdIndI1* inst = (LdIndI1*)instWords;
        inst->__opcode = (OpcodeEnum)99;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndU1:
    {
        LdIndU1* inst = (LdIndU1*)instWords;
        inst->__opcode = (OpcodeEnum)100;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndI2:
    {
        LdIndI2* inst = (LdIndI2*)instWords;
        inst->__opcode = (OpcodeEnum)101;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndI2Unaligned:
    {
        LdIndI2Unaligned* inst = (LdIndI2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)102;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndU2:
    {
        LdIndU2* inst = (LdIndU2*)instWords;
        inst->__opcode = (OpcodeEnum)103;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndU2Unaligned:
    {
        LdIndU2Unaligned* inst = (LdIndU2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)104;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndI4:
    {
        LdIndI4* inst = (LdIndI4*)instWords;
        inst->__opcode = (OpcodeEnum)105;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndI4Unaligned:
    {
        LdIndI4Unaligned* inst = (LdIndI4Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)106;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndI8:
    {
        LdIndI8* inst = (LdIndI8*)instWords;
        inst->__opcode = (OpcodeEnum)107;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdIndI8Unaligned:
    {
        LdIndI8Unaligned* inst = (LdIndI8Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)108;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI1:
    {
        StIndI1* inst = (StIndI1*)instWords;
        inst->__opcode = (OpcodeEnum)109;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI2:
    {
        StIndI2* inst = (StIndI2*)instWords;
        inst->__opcode = (OpcodeEnum)110;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI2Unaligned:
    {
        StIndI2Unaligned* inst = (StIndI2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)111;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI4:
    {
        StIndI4* inst = (StIndI4*)instWords;
        inst->__opcode = (OpcodeEnum)112;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI4Unaligned:
    {
        StIndI4Unaligned* inst = (StIndI4Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)113;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI8:
    {
        StIndI8* inst = (StIndI8*)instWords;
        inst->__opcode = (OpcodeEnum)114;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI8Unaligned:
    {
        StIndI8Unaligned* inst = (StIndI8Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)115;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI8I4:
    {
        StIndI8I4* inst = (StIndI8I4*)instWords;
        inst->__opcode = (OpcodeEnum)116;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI8I4Unaligned:
    {
        StIndI8I4Unaligned* inst = (StIndI8I4Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)117;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI8U4:
    {
        StIndI8U4* inst = (StIndI8U4*)instWords;
        inst->__opcode = (OpcodeEnum)118;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndI8U4Unaligned:
    {
        StIndI8U4Unaligned* inst = (StIndI8U4Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)119;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StIndRef:
    {
        StIndRef* inst = (StIndRef*)instWords;
        inst->__opcode = (OpcodeEnum)120;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::AddI8:
    {
        AddI8* inst = (AddI8*)instWords;
        inst->__opcode = (OpcodeEnum)121;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddR4:
    {
        AddR4* inst = (AddR4*)instWords;
        inst->__opcode = (OpcodeEnum)122;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddR8:
    {
        AddR8* inst = (AddR8*)instWords;
        inst->__opcode = (OpcodeEnum)123;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubI8:
    {
        SubI8* inst = (SubI8*)instWords;
        inst->__opcode = (OpcodeEnum)124;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubR4:
    {
        SubR4* inst = (SubR4*)instWords;
        inst->__opcode = (OpcodeEnum)125;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubR8:
    {
        SubR8* inst = (SubR8*)instWords;
        inst->__opcode = (OpcodeEnum)126;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulI8:
    {
        MulI8* inst = (MulI8*)instWords;
        inst->__opcode = (OpcodeEnum)127;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulR4:
    {
        MulR4* inst = (MulR4*)instWords;
        inst->__opcode = (OpcodeEnum)128;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulR8:
    {
        MulR8* inst = (MulR8*)instWords;
        inst->__opcode = (OpcodeEnum)129;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivI4:
    {
        DivI4* inst = (DivI4*)instWords;
        inst->__opcode = (OpcodeEnum)130;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivI8:
    {
        DivI8* inst = (DivI8*)instWords;
        inst->__opcode = (OpcodeEnum)131;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivR4:
    {
        DivR4* inst = (DivR4*)instWords;
        inst->__opcode = (OpcodeEnum)132;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivR8:
    {
        DivR8* inst = (DivR8*)instWords;
        inst->__opcode = (OpcodeEnum)133;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivUnI4:
    {
        DivUnI4* inst = (DivUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)134;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivUnI8:
    {
        DivUnI8* inst = (DivUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)135;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemI4:
    {
        RemI4* inst = (RemI4*)instWords;
        inst->__opcode = (OpcodeEnum)136;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemI8:
    {
        RemI8* inst = (RemI8*)instWords;
        inst->__opcode = (OpcodeEnum)137;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemR4:
    {
        RemR4* inst = (RemR4*)instWords;
        inst->__opcode = (OpcodeEnum)138;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemR8:
    {
        RemR8* inst = (RemR8*)instWords;
        inst->__opcode = (OpcodeEnum)139;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemUnI4:
    {
        RemUnI4* inst = (RemUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)140;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemUnI8:
    {
        RemUnI8* inst = (RemUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)141;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AndI4:
    {
        AndI4* inst = (AndI4*)instWords;
        inst->__opcode = (OpcodeEnum)142;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AndI8:
    {
        AndI8* inst = (AndI8*)instWords;
        inst->__opcode = (OpcodeEnum)143;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::OrI4:
    {
        OrI4* inst = (OrI4*)instWords;
        inst->__opcode = (OpcodeEnum)144;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::OrI8:
    {
        OrI8* inst = (OrI8*)instWords;
        inst->__opcode = (OpcodeEnum)145;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::XorI4:
    {
        XorI4* inst = (XorI4*)instWords;
        inst->__opcode = (OpcodeEnum)146;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::XorI8:
    {
        XorI8* inst = (XorI8*)instWords;
        inst->__opcode = (OpcodeEnum)147;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShlI4:
    {
        ShlI4* inst = (ShlI4*)instWords;
        inst->__opcode = (OpcodeEnum)148;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShlI8:
    {
        ShlI8* inst = (ShlI8*)instWords;
        inst->__opcode = (OpcodeEnum)149;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrI4:
    {
        ShrI4* inst = (ShrI4*)instWords;
        inst->__opcode = (OpcodeEnum)150;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrI8:
    {
        ShrI8* inst = (ShrI8*)instWords;
        inst->__opcode = (OpcodeEnum)151;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrUnI4:
    {
        ShrUnI4* inst = (ShrUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)152;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrUnI8:
    {
        ShrUnI8* inst = (ShrUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)153;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddI4Imm:
    {
        AddI4Imm* inst = (AddI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)154;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddI8Imm:
    {
        AddI8Imm* inst = (AddI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)155;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::AddR4Imm:
    {
        AddR4Imm* inst = (AddR4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)156;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddR8Imm:
    {
        AddR8Imm* inst = (AddR8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)157;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::SubI4Imm:
    {
        SubI4Imm* inst = (SubI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)158;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubI8Imm:
    {
        SubI8Imm* inst = (SubI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)159;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::SubR4Imm:
    {
        SubR4Imm* inst = (SubR4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)160;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubR8Imm:
    {
        SubR8Imm* inst = (SubR8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)161;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::MulI4Imm:
    {
        MulI4Imm* inst = (MulI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)162;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulI8Imm:
    {
        MulI8Imm* inst = (MulI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)163;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::MulR4Imm:
    {
        MulR4Imm* inst = (MulR4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)164;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulR8Imm:
    {
        MulR8Imm* inst = (MulR8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)165;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::DivI4Imm:
    {
        DivI4Imm* inst = (DivI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)166;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivI8Imm:
    {
        DivI8Imm* inst = (DivI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)167;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::DivR4Imm:
    {
        DivR4Imm* inst = (DivR4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)168;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivR8Imm:
    {
        DivR8Imm* inst = (DivR8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)169;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::RemI4Imm:
    {
        RemI4Imm* inst = (RemI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)170;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemI8Imm:
    {
        RemI8Imm* inst = (RemI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)171;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::RemR4Imm:
    {
        RemR4Imm* inst = (RemR4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)172;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemR8Imm:
    {
        RemR8Imm* inst = (RemR8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)173;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::DivUnI4Imm:
    {
        DivUnI4Imm* inst = (DivUnI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)174;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivUnI8Imm:
    {
        DivUnI8Imm* inst = (DivUnI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)175;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::RemUnI4Imm:
    {
        RemUnI4Imm* inst = (RemUnI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)176;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemUnI8Imm:
    {
        RemUnI8Imm* inst = (RemUnI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)177;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::AndI4Imm:
    {
        AndI4Imm* inst = (AndI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)178;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AndI8Imm:
    {
        AndI8Imm* inst = (AndI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)179;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::OrI4Imm:
    {
        OrI4Imm* inst = (OrI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)180;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::OrI8Imm:
    {
        OrI8Imm* inst = (OrI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)181;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::XorI4Imm:
    {
        XorI4Imm* inst = (XorI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)182;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::XorI8Imm:
    {
        XorI8Imm* inst = (XorI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)183;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::AddI4ImmI1:
    {
        AddI4ImmI1* inst = (AddI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)184;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubI4ImmI1:
    {
        SubI4ImmI1* inst = (SubI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)185;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulI4ImmI1:
    {
        MulI4ImmI1* inst = (MulI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)186;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivI4ImmI1:
    {
        DivI4ImmI1* inst = (DivI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)187;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemI4ImmI1:
    {
        RemI4ImmI1* inst = (RemI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)188;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivUnI4ImmI1:
    {
        DivUnI4ImmI1* inst = (DivUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)189;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemUnI4ImmI1:
    {
        RemUnI4ImmI1* inst = (RemUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)190;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AndI4ImmI1:
    {
        AndI4ImmI1* inst = (AndI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)191;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::OrI4ImmI1:
    {
        OrI4ImmI1* inst = (OrI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)192;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::XorI4ImmI1:
    {
        XorI4ImmI1* inst = (XorI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)193;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShlI4ImmI1:
    {
        ShlI4ImmI1* inst = (ShlI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)194;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrI4ImmI1:
    {
        ShrI4ImmI1* inst = (ShrI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)195;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrUnI4ImmI1:
    {
        ShrUnI4ImmI1* inst = (ShrUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)196;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddI8ImmI1:
    {
        AddI8ImmI1* inst = (AddI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)197;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubI8ImmI1:
    {
        SubI8ImmI1* inst = (SubI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)198;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulI8ImmI1:
    {
        MulI8ImmI1* inst = (MulI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)199;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivI8ImmI1:
    {
        DivI8ImmI1* inst = (DivI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)200;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemI8ImmI1:
    {
        RemI8ImmI1* inst = (RemI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)201;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::DivUnI8ImmI1:
    {
        DivUnI8ImmI1* inst = (DivUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)202;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RemUnI8ImmI1:
    {
        RemUnI8ImmI1* inst = (RemUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)203;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AndI8ImmI1:
    {
        AndI8ImmI1* inst = (AndI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)204;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::OrI8ImmI1:
    {
        OrI8ImmI1* inst = (OrI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)205;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::XorI8ImmI1:
    {
        XorI8ImmI1* inst = (XorI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)206;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShlI8ImmI1:
    {
        ShlI8ImmI1* inst = (ShlI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)207;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrI8ImmI1:
    {
        ShrI8ImmI1* inst = (ShrI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)208;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ShrUnI8ImmI1:
    {
        ShrUnI8ImmI1* inst = (ShrUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)209;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BeqI4Imm:
    {
        BeqI4Imm* inst = (BeqI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)210;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BeqI4ImmI1:
    {
        BeqI4ImmI1* inst = (BeqI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)211;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BneUnI4Imm:
    {
        BneUnI4Imm* inst = (BneUnI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)212;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BneUnI4ImmI1:
    {
        BneUnI4ImmI1* inst = (BneUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)213;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeI4Imm:
    {
        BgeI4Imm* inst = (BgeI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)214;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeI4ImmI1:
    {
        BgeI4ImmI1* inst = (BgeI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)215;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtI4Imm:
    {
        BgtI4Imm* inst = (BgtI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)216;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtI4ImmI1:
    {
        BgtI4ImmI1* inst = (BgtI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)217;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleI4Imm:
    {
        BleI4Imm* inst = (BleI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)218;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleI4ImmI1:
    {
        BleI4ImmI1* inst = (BleI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)219;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltI4Imm:
    {
        BltI4Imm* inst = (BltI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)220;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltI4ImmI1:
    {
        BltI4ImmI1* inst = (BltI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)221;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnI4Imm:
    {
        BgeUnI4Imm* inst = (BgeUnI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)222;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnI4ImmI1:
    {
        BgeUnI4ImmI1* inst = (BgeUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)223;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnI4Imm:
    {
        BgtUnI4Imm* inst = (BgtUnI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)224;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnI4ImmI1:
    {
        BgtUnI4ImmI1* inst = (BgtUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)225;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleUnI4Imm:
    {
        BleUnI4Imm* inst = (BleUnI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)226;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleUnI4ImmI1:
    {
        BleUnI4ImmI1* inst = (BleUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)227;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltUnI4Imm:
    {
        BltUnI4Imm* inst = (BltUnI4Imm*)instWords;
        inst->__opcode = (OpcodeEnum)228;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int32_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltUnI4ImmI1:
    {
        BltUnI4ImmI1* inst = (BltUnI4ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)229;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BeqI8Imm:
    {
        BeqI8Imm* inst = (BeqI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)230;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BeqI8ImmI1:
    {
        BeqI8ImmI1* inst = (BeqI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)231;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BneUnI8Imm:
    {
        BneUnI8Imm* inst = (BneUnI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)232;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BneUnI8ImmI1:
    {
        BneUnI8ImmI1* inst = (BneUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)233;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeI8Imm:
    {
        BgeI8Imm* inst = (BgeI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)234;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BgeI8ImmI1:
    {
        BgeI8ImmI1* inst = (BgeI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)235;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtI8Imm:
    {
        BgtI8Imm* inst = (BgtI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)236;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BgtI8ImmI1:
    {
        BgtI8ImmI1* inst = (BgtI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)237;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleI8Imm:
    {
        BleI8Imm* inst = (BleI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)238;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BleI8ImmI1:
    {
        BleI8ImmI1* inst = (BleI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)239;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltI8Imm:
    {
        BltI8Imm* inst = (BltI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)240;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BltI8ImmI1:
    {
        BltI8ImmI1* inst = (BltI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)241;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnI8Imm:
    {
        BgeUnI8Imm* inst = (BgeUnI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)242;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BgeUnI8ImmI1:
    {
        BgeUnI8ImmI1* inst = (BgeUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)243;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnI8Imm:
    {
        BgtUnI8Imm* inst = (BgtUnI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)244;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BgtUnI8ImmI1:
    {
        BgtUnI8ImmI1* inst = (BgtUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)245;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BleUnI8Imm:
    {
        BleUnI8Imm* inst = (BleUnI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)246;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BleUnI8ImmI1:
    {
        BleUnI8ImmI1* inst = (BleUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)247;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::BltUnI8Imm:
    {
        BltUnI8Imm* inst = (BltUnI8Imm*)instWords;
        inst->__opcode = (OpcodeEnum)248;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm_lo = instData->GetArg(1).GetU32();
        inst->imm_hi = instData->GetArg(2).GetU32();
        inst->target = (int32_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::BltUnI8ImmI1:
    {
        BltUnI8ImmI1* inst = (BltUnI8ImmI1*)instWords;
        inst->__opcode = (OpcodeEnum)249;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->imm = (int8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NegI4:
    {
        NegI4* inst = (NegI4*)instWords;
        inst->__opcode = (OpcodeEnum)250;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::NegI8:
    {
        NegI8* inst = (NegI8*)instWords;
        inst->__opcode = (OpcodeEnum)251;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::NegR4:
    {
        NegR4* inst = (NegR4*)instWords;
        inst->__opcode = (OpcodeEnum)252;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::NegR8:
    {
        NegR8* inst = (NegR8*)instWords;
        inst->__opcode = (OpcodeEnum)253;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::NotI4:
    {
        NotI4* inst = (NotI4*)instWords;
        inst->__opcode = (OpcodeEnum)254;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::NotI8:
    {
        NotI8* inst = (NotI8*)instWords;
        inst->__opcode = (OpcodeEnum)255;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::AddOvfI4:
    {
        AddOvfI4* inst = (AddOvfI4*)instWords;
        inst->__opcode = (OpcodeEnum)256;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddOvfI8:
    {
        AddOvfI8* inst = (AddOvfI8*)instWords;
        inst->__opcode = (OpcodeEnum)257;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddOvfUnI4:
    {
        AddOvfUnI4* inst = (AddOvfUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)258;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AddOvfUnI8:
    {
        AddOvfUnI8* inst = (AddOvfUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)259;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulOvfI4:
    {
        MulOvfI4* inst = (MulOvfI4*)instWords;
        inst->__opcode = (OpcodeEnum)260;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulOvfI8:
    {
        MulOvfI8* inst = (MulOvfI8*)instWords;
        inst->__opcode = (OpcodeEnum)261;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulOvfUnI4:
    {
        MulOvfUnI4* inst = (MulOvfUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)262;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MulOvfUnI8:
    {
        MulOvfUnI8* inst = (MulOvfUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)263;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubOvfI4:
    {
        SubOvfI4* inst = (SubOvfI4*)instWords;
        inst->__opcode = (OpcodeEnum)264;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubOvfI8:
    {
        SubOvfI8* inst = (SubOvfI8*)instWords;
        inst->__opcode = (OpcodeEnum)265;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubOvfUnI4:
    {
        SubOvfUnI4* inst = (SubOvfUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)266;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SubOvfUnI8:
    {
        SubOvfUnI8* inst = (SubOvfUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)267;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::ConvI1I4:
    {
        ConvI1I4* inst = (ConvI1I4*)instWords;
        inst->__opcode = (OpcodeEnum)268;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI1I8:
    {
        ConvI1I8* inst = (ConvI1I8*)instWords;
        inst->__opcode = (OpcodeEnum)269;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI1R4:
    {
        ConvI1R4* inst = (ConvI1R4*)instWords;
        inst->__opcode = (OpcodeEnum)270;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI1R8:
    {
        ConvI1R8* inst = (ConvI1R8*)instWords;
        inst->__opcode = (OpcodeEnum)271;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU1I4:
    {
        ConvU1I4* inst = (ConvU1I4*)instWords;
        inst->__opcode = (OpcodeEnum)272;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU1I8:
    {
        ConvU1I8* inst = (ConvU1I8*)instWords;
        inst->__opcode = (OpcodeEnum)273;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU1R4:
    {
        ConvU1R4* inst = (ConvU1R4*)instWords;
        inst->__opcode = (OpcodeEnum)274;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU1R8:
    {
        ConvU1R8* inst = (ConvU1R8*)instWords;
        inst->__opcode = (OpcodeEnum)275;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI2I4:
    {
        ConvI2I4* inst = (ConvI2I4*)instWords;
        inst->__opcode = (OpcodeEnum)276;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI2I8:
    {
        ConvI2I8* inst = (ConvI2I8*)instWords;
        inst->__opcode = (OpcodeEnum)277;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI2R4:
    {
        ConvI2R4* inst = (ConvI2R4*)instWords;
        inst->__opcode = (OpcodeEnum)278;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI2R8:
    {
        ConvI2R8* inst = (ConvI2R8*)instWords;
        inst->__opcode = (OpcodeEnum)279;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU2I4:
    {
        ConvU2I4* inst = (ConvU2I4*)instWords;
        inst->__opcode = (OpcodeEnum)280;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU2I8:
    {
        ConvU2I8* inst = (ConvU2I8*)instWords;
        inst->__opcode = (OpcodeEnum)281;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU2R4:
    {
        ConvU2R4* inst = (ConvU2R4*)instWords;
        inst->__opcode = (OpcodeEnum)282;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU2R8:
    {
        ConvU2R8* inst = (ConvU2R8*)instWords;
        inst->__opcode = (OpcodeEnum)283;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI4I8:
    {
        ConvI4I8* inst = (ConvI4I8*)instWords;
        inst->__opcode = (OpcodeEnum)284;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI4R4:
    {
        ConvI4R4* inst = (ConvI4R4*)instWords;
        inst->__opcode = (OpcodeEnum)285;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI4R8:
    {
        ConvI4R8* inst = (ConvI4R8*)instWords;
        inst->__opcode = (OpcodeEnum)286;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU4I8:
    {
        ConvU4I8* inst = (ConvU4I8*)instWords;
        inst->__opcode = (OpcodeEnum)287;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU4R4:
    {
        ConvU4R4* inst = (ConvU4R4*)instWords;
        inst->__opcode = (OpcodeEnum)288;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU4R8:
    {
        ConvU4R8* inst = (ConvU4R8*)instWords;
        inst->__opcode = (OpcodeEnum)289;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI8I4:
    {
        ConvI8I4* inst = (ConvI8I4*)instWords;
        inst->__opcode = (OpcodeEnum)290;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI8U4:
    {
        ConvI8U4* inst = (ConvI8U4*)instWords;
        inst->__opcode = (OpcodeEnum)291;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI8R4:
    {
        ConvI8R4* inst = (ConvI8R4*)instWords;
        inst->__opcode = (OpcodeEnum)292;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvI8R8:
    {
        ConvI8R8* inst = (ConvI8R8*)instWords;
        inst->__opcode = (OpcodeEnum)293;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU8I4:
    {
        ConvU8I4* inst = (ConvU8I4*)instWords;
        inst->__opcode = (OpcodeEnum)294;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU8R4:
    {
        ConvU8R4* inst = (ConvU8R4*)instWords;
        inst->__opcode = (OpcodeEnum)295;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvU8R8:
    {
        ConvU8R8* inst = (ConvU8R8*)instWords;
        inst->__opcode = (OpcodeEnum)296;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvR4I4:
    {
        ConvR4I4* inst = (ConvR4I4*)instWords;
        inst->__opcode = (OpcodeEnum)297;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvR4I8:
    {
        ConvR4I8* inst = (ConvR4I8*)instWords;
        inst->__opcode = (OpcodeEnum)298;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvR4R8:
    {
        ConvR4R8* inst = (ConvR4R8*)instWords;
        inst->__opcode = (OpcodeEnum)299;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvR8I4:
    {
        ConvR8I4* inst = (ConvR8I4*)instWords;
        inst->__opcode = (OpcodeEnum)300;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvR8I8:
    {
        ConvR8I8* inst = (ConvR8I8*)instWords;
        inst->__opcode = (OpcodeEnum)301;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvR8R4:
    {
        ConvR8R4* inst = (ConvR8R4*)instWords;
        inst->__opcode = (OpcodeEnum)302;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1I4:
    {
        ConvOvfI1I4* inst = (ConvOvfI1I4*)instWords;
        inst->__opcode = (OpcodeEnum)303;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1I8:
    {
        ConvOvfI1I8* inst = (ConvOvfI1I8*)instWords;
        inst->__opcode = (OpcodeEnum)304;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1R4:
    {
        ConvOvfI1R4* inst = (ConvOvfI1R4*)instWords;
        inst->__opcode = (OpcodeEnum)305;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1R8:
    {
        ConvOvfI1R8* inst = (ConvOvfI1R8*)instWords;
        inst->__opcode = (OpcodeEnum)306;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1I4:
    {
        ConvOvfU1I4* inst = (ConvOvfU1I4*)instWords;
        inst->__opcode = (OpcodeEnum)307;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1I8:
    {
        ConvOvfU1I8* inst = (ConvOvfU1I8*)instWords;
        inst->__opcode = (OpcodeEnum)308;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1R4:
    {
        ConvOvfU1R4* inst = (ConvOvfU1R4*)instWords;
        inst->__opcode = (OpcodeEnum)309;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1R8:
    {
        ConvOvfU1R8* inst = (ConvOvfU1R8*)instWords;
        inst->__opcode = (OpcodeEnum)310;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2I4:
    {
        ConvOvfI2I4* inst = (ConvOvfI2I4*)instWords;
        inst->__opcode = (OpcodeEnum)311;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2I8:
    {
        ConvOvfI2I8* inst = (ConvOvfI2I8*)instWords;
        inst->__opcode = (OpcodeEnum)312;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2R4:
    {
        ConvOvfI2R4* inst = (ConvOvfI2R4*)instWords;
        inst->__opcode = (OpcodeEnum)313;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2R8:
    {
        ConvOvfI2R8* inst = (ConvOvfI2R8*)instWords;
        inst->__opcode = (OpcodeEnum)314;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2I4:
    {
        ConvOvfU2I4* inst = (ConvOvfU2I4*)instWords;
        inst->__opcode = (OpcodeEnum)315;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2I8:
    {
        ConvOvfU2I8* inst = (ConvOvfU2I8*)instWords;
        inst->__opcode = (OpcodeEnum)316;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2R4:
    {
        ConvOvfU2R4* inst = (ConvOvfU2R4*)instWords;
        inst->__opcode = (OpcodeEnum)317;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2R8:
    {
        ConvOvfU2R8* inst = (ConvOvfU2R8*)instWords;
        inst->__opcode = (OpcodeEnum)318;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI4I8:
    {
        ConvOvfI4I8* inst = (ConvOvfI4I8*)instWords;
        inst->__opcode = (OpcodeEnum)319;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI4R4:
    {
        ConvOvfI4R4* inst = (ConvOvfI4R4*)instWords;
        inst->__opcode = (OpcodeEnum)320;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI4R8:
    {
        ConvOvfI4R8* inst = (ConvOvfI4R8*)instWords;
        inst->__opcode = (OpcodeEnum)321;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU4I4:
    {
        ConvOvfU4I4* inst = (ConvOvfU4I4*)instWords;
        inst->__opcode = (OpcodeEnum)322;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU4I8:
    {
        ConvOvfU4I8* inst = (ConvOvfU4I8*)instWords;
        inst->__opcode = (OpcodeEnum)323;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU4R4:
    {
        ConvOvfU4R4* inst = (ConvOvfU4R4*)instWords;
        inst->__opcode = (OpcodeEnum)324;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU4R8:
    {
        ConvOvfU4R8* inst = (ConvOvfU4R8*)instWords;
        inst->__opcode = (OpcodeEnum)325;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI8R4:
    {
        ConvOvfI8R4* inst = (ConvOvfI8R4*)instWords;
        inst->__opcode = (OpcodeEnum)326;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI8R8:
    {
        ConvOvfI8R8* inst = (ConvOvfI8R8*)instWords;
        inst->__opcode = (OpcodeEnum)327;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU8I4:
    {
        ConvOvfU8I4* inst = (ConvOvfU8I4*)instWords;
        inst->__opcode = (OpcodeEnum)328;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU8I8:
    {
        ConvOvfU8I8* inst = (ConvOvfU8I8*)instWords;
        inst->__opcode = (OpcodeEnum)329;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU8R4:
    {
        ConvOvfU8R4* inst = (ConvOvfU8R4*)instWords;
        inst->__opcode = (OpcodeEnum)330;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU8R8:
    {
        ConvOvfU8R8* inst = (ConvOvfU8R8*)instWords;
        inst->__opcode = (OpcodeEnum)331;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1UnI4:
    {
        ConvOvfI1UnI4* inst = (ConvOvfI1UnI4*)instWords;
        inst->__opcode = (OpcodeEnum)332;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1UnI8:
    {
        ConvOvfI1UnI8* inst = (ConvOvfI1UnI8*)instWords;
        inst->__opcode = (OpcodeEnum)333;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1UnR4:
    {
        ConvOvfI1UnR4* inst = (ConvOvfI1UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)334;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI1UnR8:
    {
        ConvOvfI1UnR8* inst = (ConvOvfI1UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)335;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1UnI4:
    {
        ConvOvfU1UnI4* inst = (ConvOvfU1UnI4*)instWords;
        inst->__opcode = (OpcodeEnum)336;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1UnI8:
    {
        ConvOvfU1UnI8* inst = (ConvOvfU1UnI8*)instWords;
        inst->__opcode = (OpcodeEnum)337;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1UnR4:
    {
        ConvOvfU1UnR4* inst = (ConvOvfU1UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)338;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU1UnR8:
    {
        ConvOvfU1UnR8* inst = (ConvOvfU1UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)339;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2UnI4:
    {
        ConvOvfI2UnI4* inst = (ConvOvfI2UnI4*)instWords;
        inst->__opcode = (OpcodeEnum)340;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2UnI8:
    {
        ConvOvfI2UnI8* inst = (ConvOvfI2UnI8*)instWords;
        inst->__opcode = (OpcodeEnum)341;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2UnR4:
    {
        ConvOvfI2UnR4* inst = (ConvOvfI2UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)342;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI2UnR8:
    {
        ConvOvfI2UnR8* inst = (ConvOvfI2UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)343;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2UnI4:
    {
        ConvOvfU2UnI4* inst = (ConvOvfU2UnI4*)instWords;
        inst->__opcode = (OpcodeEnum)344;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2UnI8:
    {
        ConvOvfU2UnI8* inst = (ConvOvfU2UnI8*)instWords;
        inst->__opcode = (OpcodeEnum)345;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2UnR4:
    {
        ConvOvfU2UnR4* inst = (ConvOvfU2UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)346;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU2UnR8:
    {
        ConvOvfU2UnR8* inst = (ConvOvfU2UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)347;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI4UnI4:
    {
        ConvOvfI4UnI4* inst = (ConvOvfI4UnI4*)instWords;
        inst->__opcode = (OpcodeEnum)348;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI4UnI8:
    {
        ConvOvfI4UnI8* inst = (ConvOvfI4UnI8*)instWords;
        inst->__opcode = (OpcodeEnum)349;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI4UnR4:
    {
        ConvOvfI4UnR4* inst = (ConvOvfI4UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)350;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI4UnR8:
    {
        ConvOvfI4UnR8* inst = (ConvOvfI4UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)351;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU4UnI8:
    {
        ConvOvfU4UnI8* inst = (ConvOvfU4UnI8*)instWords;
        inst->__opcode = (OpcodeEnum)352;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU4UnR4:
    {
        ConvOvfU4UnR4* inst = (ConvOvfU4UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)353;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU4UnR8:
    {
        ConvOvfU4UnR8* inst = (ConvOvfU4UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)354;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI8UnI8:
    {
        ConvOvfI8UnI8* inst = (ConvOvfI8UnI8*)instWords;
        inst->__opcode = (OpcodeEnum)355;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI8UnR4:
    {
        ConvOvfI8UnR4* inst = (ConvOvfI8UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)356;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfI8UnR8:
    {
        ConvOvfI8UnR8* inst = (ConvOvfI8UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)357;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU8UnR4:
    {
        ConvOvfU8UnR4* inst = (ConvOvfU8UnR4*)instWords;
        inst->__opcode = (OpcodeEnum)358;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::ConvOvfU8UnR8:
    {
        ConvOvfU8UnR8* inst = (ConvOvfU8UnR8*)instWords;
        inst->__opcode = (OpcodeEnum)359;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CeqI4:
    {
        CeqI4* inst = (CeqI4*)instWords;
        inst->__opcode = (OpcodeEnum)360;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CeqI8:
    {
        CeqI8* inst = (CeqI8*)instWords;
        inst->__opcode = (OpcodeEnum)361;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CeqR4:
    {
        CeqR4* inst = (CeqR4*)instWords;
        inst->__opcode = (OpcodeEnum)362;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CeqR8:
    {
        CeqR8* inst = (CeqR8*)instWords;
        inst->__opcode = (OpcodeEnum)363;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtI4:
    {
        CgtI4* inst = (CgtI4*)instWords;
        inst->__opcode = (OpcodeEnum)364;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtI8:
    {
        CgtI8* inst = (CgtI8*)instWords;
        inst->__opcode = (OpcodeEnum)365;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtR4:
    {
        CgtR4* inst = (CgtR4*)instWords;
        inst->__opcode = (OpcodeEnum)366;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtR8:
    {
        CgtR8* inst = (CgtR8*)instWords;
        inst->__opcode = (OpcodeEnum)367;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtUnI4:
    {
        CgtUnI4* inst = (CgtUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)368;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtUnI8:
    {
        CgtUnI8* inst = (CgtUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)369;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtUnR4:
    {
        CgtUnR4* inst = (CgtUnR4*)instWords;
        inst->__opcode = (OpcodeEnum)370;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CgtUnR8:
    {
        CgtUnR8* inst = (CgtUnR8*)instWords;
        inst->__opcode = (OpcodeEnum)371;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltI4:
    {
        CltI4* inst = (CltI4*)instWords;
        inst->__opcode = (OpcodeEnum)372;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltI8:
    {
        CltI8* inst = (CltI8*)instWords;
        inst->__opcode = (OpcodeEnum)373;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltR4:
    {
        CltR4* inst = (CltR4*)instWords;
        inst->__opcode = (OpcodeEnum)374;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltR8:
    {
        CltR8* inst = (CltR8*)instWords;
        inst->__opcode = (OpcodeEnum)375;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltUnI4:
    {
        CltUnI4* inst = (CltUnI4*)instWords;
        inst->__opcode = (OpcodeEnum)376;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltUnI8:
    {
        CltUnI8* inst = (CltUnI8*)instWords;
        inst->__opcode = (OpcodeEnum)377;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltUnR4:
    {
        CltUnR4* inst = (CltUnR4*)instWords;
        inst->__opcode = (OpcodeEnum)378;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CltUnR8:
    {
        CltUnR8* inst = (CltUnR8*)instWords;
        inst->__opcode = (OpcodeEnum)379;
        inst->arg1 = (uint16_t)instData->GetArg(0).GetU32();
        inst->arg2 = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::InitObjI1:
    {
        InitObjI1* inst = (InitObjI1*)instWords;
        inst->__opcode = (OpcodeEnum)380;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjI2:
    {
        InitObjI2* inst = (InitObjI2*)instWords;
        inst->__opcode = (OpcodeEnum)381;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjI2Unaligned:
    {
        InitObjI2Unaligned* inst = (InitObjI2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)382;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjI4:
    {
        InitObjI4* inst = (InitObjI4*)instWords;
        inst->__opcode = (OpcodeEnum)383;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjI4Unaligned:
    {
        InitObjI4Unaligned* inst = (InitObjI4Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)384;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjI8:
    {
        InitObjI8* inst = (InitObjI8*)instWords;
        inst->__opcode = (OpcodeEnum)385;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjI8Unaligned:
    {
        InitObjI8Unaligned* inst = (InitObjI8Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)386;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObj12:
    {
        InitObj12* inst = (InitObj12*)instWords;
        inst->__opcode = (OpcodeEnum)387;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObj16:
    {
        InitObj16* inst = (InitObj16*)instWords;
        inst->__opcode = (OpcodeEnum)388;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObj20:
    {
        InitObj20* inst = (InitObj20*)instWords;
        inst->__opcode = (OpcodeEnum)389;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObj24:
    {
        InitObj24* inst = (InitObj24*)instWords;
        inst->__opcode = (OpcodeEnum)390;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjRef:
    {
        InitObjRef* inst = (InitObjRef*)instWords;
        inst->__opcode = (OpcodeEnum)391;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::InitObjAny:
    {
        InitObjAny* inst = (InitObjAny*)instWords;
        inst->__opcode = (OpcodeEnum)392;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->size = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::InitObjAnyRef:
    {
        InitObjAnyRef* inst = (InitObjAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)393;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->size = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObjI1:
    {
        CpObjI1* inst = (CpObjI1*)instWords;
        inst->__opcode = (OpcodeEnum)394;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObjI2:
    {
        CpObjI2* inst = (CpObjI2*)instWords;
        inst->__opcode = (OpcodeEnum)395;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObjI4:
    {
        CpObjI4* inst = (CpObjI4*)instWords;
        inst->__opcode = (OpcodeEnum)396;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObjI8:
    {
        CpObjI8* inst = (CpObjI8*)instWords;
        inst->__opcode = (OpcodeEnum)397;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObj12:
    {
        CpObj12* inst = (CpObj12*)instWords;
        inst->__opcode = (OpcodeEnum)398;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObj16:
    {
        CpObj16* inst = (CpObj16*)instWords;
        inst->__opcode = (OpcodeEnum)399;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObj20:
    {
        CpObj20* inst = (CpObj20*)instWords;
        inst->__opcode = (OpcodeEnum)400;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObj24:
    {
        CpObj24* inst = (CpObj24*)instWords;
        inst->__opcode = (OpcodeEnum)401;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObjRef:
    {
        CpObjRef* inst = (CpObjRef*)instWords;
        inst->__opcode = (OpcodeEnum)402;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CpObjAny:
    {
        CpObjAny* inst = (CpObjAny*)instWords;
        inst->__opcode = (OpcodeEnum)403;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CpObjAnyRef:
    {
        CpObjAnyRef* inst = (CpObjAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)404;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdObjI1:
    {
        LdObjI1* inst = (LdObjI1*)instWords;
        inst->__opcode = (OpcodeEnum)405;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObjI2:
    {
        LdObjI2* inst = (LdObjI2*)instWords;
        inst->__opcode = (OpcodeEnum)406;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObjI4:
    {
        LdObjI4* inst = (LdObjI4*)instWords;
        inst->__opcode = (OpcodeEnum)407;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObjI8:
    {
        LdObjI8* inst = (LdObjI8*)instWords;
        inst->__opcode = (OpcodeEnum)408;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObj12:
    {
        LdObj12* inst = (LdObj12*)instWords;
        inst->__opcode = (OpcodeEnum)409;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObj16:
    {
        LdObj16* inst = (LdObj16*)instWords;
        inst->__opcode = (OpcodeEnum)410;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObj20:
    {
        LdObj20* inst = (LdObj20*)instWords;
        inst->__opcode = (OpcodeEnum)411;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObj24:
    {
        LdObj24* inst = (LdObj24*)instWords;
        inst->__opcode = (OpcodeEnum)412;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObjRef:
    {
        LdObjRef* inst = (LdObjRef*)instWords;
        inst->__opcode = (OpcodeEnum)413;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdObjAny:
    {
        LdObjAny* inst = (LdObjAny*)instWords;
        inst->__opcode = (OpcodeEnum)414;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdObjAnyRef:
    {
        LdObjAnyRef* inst = (LdObjAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)415;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StObjRef:
    {
        StObjRef* inst = (StObjRef*)instWords;
        inst->__opcode = (OpcodeEnum)416;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->addr = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StObjAny:
    {
        StObjAny* inst = (StObjAny*)instWords;
        inst->__opcode = (OpcodeEnum)417;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->addr = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StObjAnyRef:
    {
        StObjAnyRef* inst = (StObjAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)418;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->addr = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CastClass:
    {
        CastClass* inst = (CastClass*)instWords;
        inst->__opcode = (OpcodeEnum)419;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::IsInst:
    {
        IsInst* inst = (IsInst*)instWords;
        inst->__opcode = (OpcodeEnum)420;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Box:
    {
        Box* inst = (Box*)instWords;
        inst->__opcode = (OpcodeEnum)421;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Unbox:
    {
        Unbox* inst = (Unbox*)instWords;
        inst->__opcode = (OpcodeEnum)422;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::UnboxAny:
    {
        UnboxAny* inst = (UnboxAny*)instWords;
        inst->__opcode = (OpcodeEnum)423;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewArr:
    {
        NewArr* inst = (NewArr*)instWords;
        inst->__opcode = (OpcodeEnum)424;
        inst->length = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->arr_klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdLen:
    {
        LdLen* inst = (LdLen*)instWords;
        inst->__opcode = (OpcodeEnum)425;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::Ldelema:
    {
        Ldelema* inst = (Ldelema*)instWords;
        inst->__opcode = (OpcodeEnum)426;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdelemaReadOnly:
    {
        LdelemaReadOnly* inst = (LdelemaReadOnly*)instWords;
        inst->__opcode = (OpcodeEnum)427;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI1:
    {
        LdelemI1* inst = (LdelemI1*)instWords;
        inst->__opcode = (OpcodeEnum)428;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemU1:
    {
        LdelemU1* inst = (LdelemU1*)instWords;
        inst->__opcode = (OpcodeEnum)429;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI2:
    {
        LdelemI2* inst = (LdelemI2*)instWords;
        inst->__opcode = (OpcodeEnum)430;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemU2:
    {
        LdelemU2* inst = (LdelemU2*)instWords;
        inst->__opcode = (OpcodeEnum)431;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI4:
    {
        LdelemI4* inst = (LdelemI4*)instWords;
        inst->__opcode = (OpcodeEnum)432;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI8:
    {
        LdelemI8* inst = (LdelemI8*)instWords;
        inst->__opcode = (OpcodeEnum)433;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemR4:
    {
        LdelemR4* inst = (LdelemR4*)instWords;
        inst->__opcode = (OpcodeEnum)434;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemR8:
    {
        LdelemR8* inst = (LdelemR8*)instWords;
        inst->__opcode = (OpcodeEnum)435;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemRef:
    {
        LdelemRef* inst = (LdelemRef*)instWords;
        inst->__opcode = (OpcodeEnum)436;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemRefWithCheck:
    {
        LdelemRefWithCheck* inst = (LdelemRefWithCheck*)instWords;
        inst->__opcode = (OpcodeEnum)437;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdelemAny:
    {
        LdelemAny* inst = (LdelemAny*)instWords;
        inst->__opcode = (OpcodeEnum)438;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StelemI1:
    {
        StelemI1* inst = (StelemI1*)instWords;
        inst->__opcode = (OpcodeEnum)439;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemI2:
    {
        StelemI2* inst = (StelemI2*)instWords;
        inst->__opcode = (OpcodeEnum)440;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemI4:
    {
        StelemI4* inst = (StelemI4*)instWords;
        inst->__opcode = (OpcodeEnum)441;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemI8:
    {
        StelemI8* inst = (StelemI8*)instWords;
        inst->__opcode = (OpcodeEnum)442;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemR4:
    {
        StelemR4* inst = (StelemR4*)instWords;
        inst->__opcode = (OpcodeEnum)443;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemR8:
    {
        StelemR8* inst = (StelemR8*)instWords;
        inst->__opcode = (OpcodeEnum)444;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemRef:
    {
        StelemRef* inst = (StelemRef*)instWords;
        inst->__opcode = (OpcodeEnum)445;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemRefWithCheck:
    {
        StelemRefWithCheck* inst = (StelemRefWithCheck*)instWords;
        inst->__opcode = (OpcodeEnum)446;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StelemAny:
    {
        StelemAny* inst = (StelemAny*)instWords;
        inst->__opcode = (OpcodeEnum)447;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StelemAnyRef:
    {
        StelemAnyRef* inst = (StelemAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)448;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdelemaIndexI8:
    {
        LdelemaIndexI8* inst = (LdelemaIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)449;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdelemaReadOnlyIndexI8:
    {
        LdelemaReadOnlyIndexI8* inst = (LdelemaReadOnlyIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)450;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI1IndexI8:
    {
        LdelemI1IndexI8* inst = (LdelemI1IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)451;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemU1IndexI8:
    {
        LdelemU1IndexI8* inst = (LdelemU1IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)452;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI2IndexI8:
    {
        LdelemI2IndexI8* inst = (LdelemI2IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)453;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemU2IndexI8:
    {
        LdelemU2IndexI8* inst = (LdelemU2IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)454;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI4IndexI8:
    {
        LdelemI4IndexI8* inst = (LdelemI4IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)455;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemI8IndexI8:
    {
        LdelemI8IndexI8* inst = (LdelemI8IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)456;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemR4IndexI8:
    {
        LdelemR4IndexI8* inst = (LdelemR4IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)457;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemR8IndexI8:
    {
        LdelemR8IndexI8* inst = (LdelemR8IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)458;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemRefIndexI8:
    {
        LdelemRefIndexI8* inst = (LdelemRefIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)459;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdelemRefWithCheckIndexI8:
    {
        LdelemRefWithCheckIndexI8* inst = (LdelemRefWithCheckIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)460;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdelemAnyIndexI8:
    {
        LdelemAnyIndexI8* inst = (LdelemAnyIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)461;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StelemI1IndexI8:
    {
        StelemI1IndexI8* inst = (StelemI1IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)462;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemI2IndexI8:
    {
        StelemI2IndexI8* inst = (StelemI2IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)463;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemI4IndexI8:
    {
        StelemI4IndexI8* inst = (StelemI4IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)464;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemI8IndexI8:
    {
        StelemI8IndexI8* inst = (StelemI8IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)465;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemR4IndexI8:
    {
        StelemR4IndexI8* inst = (StelemR4IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)466;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemR8IndexI8:
    {
        StelemR8IndexI8* inst = (StelemR8IndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)467;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemRefIndexI8:
    {
        StelemRefIndexI8* inst = (StelemRefIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)468;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StelemRefWithCheckIndexI8:
    {
        StelemRefWithCheckIndexI8* inst = (StelemRefWithCheckIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)469;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StelemAnyIndexI8:
    {
        StelemAnyIndexI8* inst = (StelemAnyIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)470;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StelemAnyRefIndexI8:
    {
        StelemAnyRefIndexI8* inst = (StelemAnyRefIndexI8*)instWords;
        inst->__opcode = (OpcodeEnum)471;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->ele_klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::MkRefAny:
    {
        MkRefAny* inst = (MkRefAny*)instWords;
        inst->__opcode = (OpcodeEnum)472;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RefAnyVal:
    {
        RefAnyVal* inst = (RefAnyVal*)instWords;
        inst->__opcode = (OpcodeEnum)473;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::RefAnyType:
    {
        RefAnyType* inst = (RefAnyType*)instWords;
        inst->__opcode = (OpcodeEnum)474;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdToken:
    {
        LdToken* inst = (LdToken*)instWords;
        inst->__opcode = (OpcodeEnum)475;
        inst->token_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CkfiniteR4:
    {
        CkfiniteR4* inst = (CkfiniteR4*)instWords;
        inst->__opcode = (OpcodeEnum)476;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::CkfiniteR8:
    {
        CkfiniteR8* inst = (CkfiniteR8*)instWords;
        inst->__opcode = (OpcodeEnum)477;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::LocAllocU4:
    {
        LocAllocU4* inst = (LocAllocU4*)instWords;
        inst->__opcode = (OpcodeEnum)478;
        inst->size = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LocAllocU8:
    {
        LocAllocU8* inst = (LocAllocU8*)instWords;
        inst->__opcode = (OpcodeEnum)479;
        inst->size = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::InitBlk:
    {
        InitBlk* inst = (InitBlk*)instWords;
        inst->__opcode = (OpcodeEnum)480;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CpBlk:
    {
        CpBlk* inst = (CpBlk*)instWords;
        inst->__opcode = (OpcodeEnum)481;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->src = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::MemoryBarrier:
    {
        MemoryBarrier* inst = (MemoryBarrier*)instWords;
        inst->__opcode = (OpcodeEnum)482;
        break;
    }
    case OpcodeEnum::Ldftn:
    {
        Ldftn* inst = (Ldftn*)instWords;
        inst->__opcode = (OpcodeEnum)483;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::Ldvirtftn:
    {
        Ldvirtftn* inst = (Ldvirtftn*)instWords;
        inst->__opcode = (OpcodeEnum)484;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldI1:
    {
        LdfldI1* inst = (LdfldI1*)instWords;
        inst->__opcode = (OpcodeEnum)485;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldU1:
    {
        LdfldU1* inst = (LdfldU1*)instWords;
        inst->__opcode = (OpcodeEnum)486;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldI2:
    {
        LdfldI2* inst = (LdfldI2*)instWords;
        inst->__opcode = (OpcodeEnum)487;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldI2Unaligned:
    {
        LdfldI2Unaligned* inst = (LdfldI2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)488;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldU2:
    {
        LdfldU2* inst = (LdfldU2*)instWords;
        inst->__opcode = (OpcodeEnum)489;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldU2Unaligned:
    {
        LdfldU2Unaligned* inst = (LdfldU2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)490;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld8:
    {
        Ldfld8* inst = (Ldfld8*)instWords;
        inst->__opcode = (OpcodeEnum)491;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld8Aligned:
    {
        Ldfld8Aligned* inst = (Ldfld8Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)492;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld12:
    {
        Ldfld12* inst = (Ldfld12*)instWords;
        inst->__opcode = (OpcodeEnum)493;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld12Aligned:
    {
        Ldfld12Aligned* inst = (Ldfld12Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)494;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld16:
    {
        Ldfld16* inst = (Ldfld16*)instWords;
        inst->__opcode = (OpcodeEnum)495;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld16Aligned:
    {
        Ldfld16Aligned* inst = (Ldfld16Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)496;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld20:
    {
        Ldfld20* inst = (Ldfld20*)instWords;
        inst->__opcode = (OpcodeEnum)497;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld24:
    {
        Ldfld24* inst = (Ldfld24*)instWords;
        inst->__opcode = (OpcodeEnum)498;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld28:
    {
        Ldfld28* inst = (Ldfld28*)instWords;
        inst->__opcode = (OpcodeEnum)499;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldfld32:
    {
        Ldfld32* inst = (Ldfld32*)instWords;
        inst->__opcode = (OpcodeEnum)500;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldAny:
    {
        LdfldAny* inst = (LdfldAny*)instWords;
        inst->__opcode = (OpcodeEnum)501;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        inst->size = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldI1:
    {
        LdvfldI1* inst = (LdvfldI1*)instWords;
        inst->__opcode = (OpcodeEnum)502;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldU1:
    {
        LdvfldU1* inst = (LdvfldU1*)instWords;
        inst->__opcode = (OpcodeEnum)503;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldI2:
    {
        LdvfldI2* inst = (LdvfldI2*)instWords;
        inst->__opcode = (OpcodeEnum)504;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldI2Unaligned:
    {
        LdvfldI2Unaligned* inst = (LdvfldI2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)505;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldU2:
    {
        LdvfldU2* inst = (LdvfldU2*)instWords;
        inst->__opcode = (OpcodeEnum)506;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldU2Unaligned:
    {
        LdvfldU2Unaligned* inst = (LdvfldU2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)507;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldI4:
    {
        LdvfldI4* inst = (LdvfldI4*)instWords;
        inst->__opcode = (OpcodeEnum)508;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldI8:
    {
        LdvfldI8* inst = (LdvfldI8*)instWords;
        inst->__opcode = (OpcodeEnum)509;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld8:
    {
        Ldvfld8* inst = (Ldvfld8*)instWords;
        inst->__opcode = (OpcodeEnum)510;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld8Aligned:
    {
        Ldvfld8Aligned* inst = (Ldvfld8Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)511;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld12:
    {
        Ldvfld12* inst = (Ldvfld12*)instWords;
        inst->__opcode = (OpcodeEnum)512;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld12Aligned:
    {
        Ldvfld12Aligned* inst = (Ldvfld12Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)513;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld16:
    {
        Ldvfld16* inst = (Ldvfld16*)instWords;
        inst->__opcode = (OpcodeEnum)514;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld16Aligned:
    {
        Ldvfld16Aligned* inst = (Ldvfld16Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)515;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld20:
    {
        Ldvfld20* inst = (Ldvfld20*)instWords;
        inst->__opcode = (OpcodeEnum)516;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld24:
    {
        Ldvfld24* inst = (Ldvfld24*)instWords;
        inst->__opcode = (OpcodeEnum)517;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld28:
    {
        Ldvfld28* inst = (Ldvfld28*)instWords;
        inst->__opcode = (OpcodeEnum)518;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldvfld32:
    {
        Ldvfld32* inst = (Ldvfld32*)instWords;
        inst->__opcode = (OpcodeEnum)519;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldAny:
    {
        LdvfldAny* inst = (LdvfldAny*)instWords;
        inst->__opcode = (OpcodeEnum)520;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        inst->size = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::Ldflda:
    {
        Ldflda* inst = (Ldflda*)instWords;
        inst->__opcode = (OpcodeEnum)521;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRefI1:
    {
        LdfldRefRefI1* inst = (LdfldRefRefI1*)instWords;
        inst->__opcode = (OpcodeEnum)522;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRefU1:
    {
        LdfldRefRefU1* inst = (LdfldRefRefU1*)instWords;
        inst->__opcode = (OpcodeEnum)523;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRefI2:
    {
        LdfldRefRefI2* inst = (LdfldRefRefI2*)instWords;
        inst->__opcode = (OpcodeEnum)524;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRefU2:
    {
        LdfldRefRefU2* inst = (LdfldRefRefU2*)instWords;
        inst->__opcode = (OpcodeEnum)525;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRefI4:
    {
        LdfldRefRefI4* inst = (LdfldRefRefI4*)instWords;
        inst->__opcode = (OpcodeEnum)526;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRefI8:
    {
        LdfldRefRefI8* inst = (LdfldRefRefI8*)instWords;
        inst->__opcode = (OpcodeEnum)527;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRef12:
    {
        LdfldRefRef12* inst = (LdfldRefRef12*)instWords;
        inst->__opcode = (OpcodeEnum)528;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRef16:
    {
        LdfldRefRef16* inst = (LdfldRefRef16*)instWords;
        inst->__opcode = (OpcodeEnum)529;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRef20:
    {
        LdfldRefRef20* inst = (LdfldRefRef20*)instWords;
        inst->__opcode = (OpcodeEnum)530;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRef24:
    {
        LdfldRefRef24* inst = (LdfldRefRef24*)instWords;
        inst->__opcode = (OpcodeEnum)531;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRef28:
    {
        LdfldRefRef28* inst = (LdfldRefRef28*)instWords;
        inst->__opcode = (OpcodeEnum)532;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefRef32:
    {
        LdfldRefRef32* inst = (LdfldRefRef32*)instWords;
        inst->__opcode = (OpcodeEnum)533;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdfldRefLdflda:
    {
        LdfldRefLdflda* inst = (LdfldRefLdflda*)instWords;
        inst->__opcode = (OpcodeEnum)534;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRefI1:
    {
        LdvfldRefI1* inst = (LdvfldRefI1*)instWords;
        inst->__opcode = (OpcodeEnum)535;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRefU1:
    {
        LdvfldRefU1* inst = (LdvfldRefU1*)instWords;
        inst->__opcode = (OpcodeEnum)536;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRefI2:
    {
        LdvfldRefI2* inst = (LdvfldRefI2*)instWords;
        inst->__opcode = (OpcodeEnum)537;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRefU2:
    {
        LdvfldRefU2* inst = (LdvfldRefU2*)instWords;
        inst->__opcode = (OpcodeEnum)538;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRefI4:
    {
        LdvfldRefI4* inst = (LdvfldRefI4*)instWords;
        inst->__opcode = (OpcodeEnum)539;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRefI8:
    {
        LdvfldRefI8* inst = (LdvfldRefI8*)instWords;
        inst->__opcode = (OpcodeEnum)540;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRef12:
    {
        LdvfldRef12* inst = (LdvfldRef12*)instWords;
        inst->__opcode = (OpcodeEnum)541;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRef16:
    {
        LdvfldRef16* inst = (LdvfldRef16*)instWords;
        inst->__opcode = (OpcodeEnum)542;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRef20:
    {
        LdvfldRef20* inst = (LdvfldRef20*)instWords;
        inst->__opcode = (OpcodeEnum)543;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRef24:
    {
        LdvfldRef24* inst = (LdvfldRef24*)instWords;
        inst->__opcode = (OpcodeEnum)544;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRef28:
    {
        LdvfldRef28* inst = (LdvfldRef28*)instWords;
        inst->__opcode = (OpcodeEnum)545;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldRef32:
    {
        LdvfldRef32* inst = (LdvfldRef32*)instWords;
        inst->__opcode = (OpcodeEnum)546;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset1 = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset2 = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StfldI1:
    {
        StfldI1* inst = (StfldI1*)instWords;
        inst->__opcode = (OpcodeEnum)547;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldI2:
    {
        StfldI2* inst = (StfldI2*)instWords;
        inst->__opcode = (OpcodeEnum)548;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldI2Unaligned:
    {
        StfldI2Unaligned* inst = (StfldI2Unaligned*)instWords;
        inst->__opcode = (OpcodeEnum)549;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldI8:
    {
        StfldI8* inst = (StfldI8*)instWords;
        inst->__opcode = (OpcodeEnum)550;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld8:
    {
        Stfld8* inst = (Stfld8*)instWords;
        inst->__opcode = (OpcodeEnum)551;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld8Aligned:
    {
        Stfld8Aligned* inst = (Stfld8Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)552;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld12:
    {
        Stfld12* inst = (Stfld12*)instWords;
        inst->__opcode = (OpcodeEnum)553;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld12Aligned:
    {
        Stfld12Aligned* inst = (Stfld12Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)554;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld16:
    {
        Stfld16* inst = (Stfld16*)instWords;
        inst->__opcode = (OpcodeEnum)555;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld16Aligned:
    {
        Stfld16Aligned* inst = (Stfld16Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)556;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld20:
    {
        Stfld20* inst = (Stfld20*)instWords;
        inst->__opcode = (OpcodeEnum)557;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld24:
    {
        Stfld24* inst = (Stfld24*)instWords;
        inst->__opcode = (OpcodeEnum)558;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld28:
    {
        Stfld28* inst = (Stfld28*)instWords;
        inst->__opcode = (OpcodeEnum)559;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stfld32:
    {
        Stfld32* inst = (Stfld32*)instWords;
        inst->__opcode = (OpcodeEnum)560;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldAny:
    {
        StfldAny* inst = (StfldAny*)instWords;
        inst->__opcode = (OpcodeEnum)561;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        inst->size = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StfldAnyRef:
    {
        StfldAnyRef* inst = (StfldAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)562;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = (uint16_t)instData->GetArg(2).GetU32();
        inst->size = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldI1:
    {
        LdsfldI1* inst = (LdsfldI1*)instWords;
        inst->__opcode = (OpcodeEnum)563;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldU1:
    {
        LdsfldU1* inst = (LdsfldU1*)instWords;
        inst->__opcode = (OpcodeEnum)564;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldI2:
    {
        LdsfldI2* inst = (LdsfldI2*)instWords;
        inst->__opcode = (OpcodeEnum)565;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldU2:
    {
        LdsfldU2* inst = (LdsfldU2*)instWords;
        inst->__opcode = (OpcodeEnum)566;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldI4:
    {
        LdsfldI4* inst = (LdsfldI4*)instWords;
        inst->__opcode = (OpcodeEnum)567;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldI8:
    {
        LdsfldI8* inst = (LdsfldI8*)instWords;
        inst->__opcode = (OpcodeEnum)568;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldsfld8:
    {
        Ldsfld8* inst = (Ldsfld8*)instWords;
        inst->__opcode = (OpcodeEnum)569;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldsfld8Aligned:
    {
        Ldsfld8Aligned* inst = (Ldsfld8Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)570;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldsfld12:
    {
        Ldsfld12* inst = (Ldsfld12*)instWords;
        inst->__opcode = (OpcodeEnum)571;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldsfld12Aligned:
    {
        Ldsfld12Aligned* inst = (Ldsfld12Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)572;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldsfld16:
    {
        Ldsfld16* inst = (Ldsfld16*)instWords;
        inst->__opcode = (OpcodeEnum)573;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Ldsfld16Aligned:
    {
        Ldsfld16Aligned* inst = (Ldsfld16Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)574;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldAny:
    {
        LdsfldAny* inst = (LdsfldAny*)instWords;
        inst->__opcode = (OpcodeEnum)575;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::Ldsflda:
    {
        Ldsflda* inst = (Ldsflda*)instWords;
        inst->__opcode = (OpcodeEnum)576;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldRvaData:
    {
        LdsfldRvaData* inst = (LdsfldRvaData*)instWords;
        inst->__opcode = (OpcodeEnum)577;
        inst->data = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldI1:
    {
        StsfldI1* inst = (StsfldI1*)instWords;
        inst->__opcode = (OpcodeEnum)578;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldI2:
    {
        StsfldI2* inst = (StsfldI2*)instWords;
        inst->__opcode = (OpcodeEnum)579;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldI4:
    {
        StsfldI4* inst = (StsfldI4*)instWords;
        inst->__opcode = (OpcodeEnum)580;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldI8:
    {
        StsfldI8* inst = (StsfldI8*)instWords;
        inst->__opcode = (OpcodeEnum)581;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stsfld8:
    {
        Stsfld8* inst = (Stsfld8*)instWords;
        inst->__opcode = (OpcodeEnum)582;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stsfld8Aligned:
    {
        Stsfld8Aligned* inst = (Stsfld8Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)583;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stsfld12:
    {
        Stsfld12* inst = (Stsfld12*)instWords;
        inst->__opcode = (OpcodeEnum)584;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stsfld12Aligned:
    {
        Stsfld12Aligned* inst = (Stsfld12Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)585;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stsfld16:
    {
        Stsfld16* inst = (Stsfld16*)instWords;
        inst->__opcode = (OpcodeEnum)586;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::Stsfld16Aligned:
    {
        Stsfld16Aligned* inst = (Stsfld16Aligned*)instWords;
        inst->__opcode = (OpcodeEnum)587;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldRef:
    {
        StsfldRef* inst = (StsfldRef*)instWords;
        inst->__opcode = (OpcodeEnum)588;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldAny:
    {
        StsfldAny* inst = (StsfldAny*)instWords;
        inst->__opcode = (OpcodeEnum)589;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        inst->value = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StsfldAnyRef:
    {
        StsfldAnyRef* inst = (StsfldAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)590;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        inst->value = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldThreadStaticI1:
    {
        LdsfldThreadStaticI1* inst = (LdsfldThreadStaticI1*)instWords;
        inst->__opcode = (OpcodeEnum)591;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldThreadStaticU1:
    {
        LdsfldThreadStaticU1* inst = (LdsfldThreadStaticU1*)instWords;
        inst->__opcode = (OpcodeEnum)592;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldThreadStaticI2:
    {
        LdsfldThreadStaticI2* inst = (LdsfldThreadStaticI2*)instWords;
        inst->__opcode = (OpcodeEnum)593;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldThreadStaticU2:
    {
        LdsfldThreadStaticU2* inst = (LdsfldThreadStaticU2*)instWords;
        inst->__opcode = (OpcodeEnum)594;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldThreadStaticI4:
    {
        LdsfldThreadStaticI4* inst = (LdsfldThreadStaticI4*)instWords;
        inst->__opcode = (OpcodeEnum)595;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldThreadStaticI8:
    {
        LdsfldThreadStaticI8* inst = (LdsfldThreadStaticI8*)instWords;
        inst->__opcode = (OpcodeEnum)596;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldThreadStaticAny:
    {
        LdsfldThreadStaticAny* inst = (LdsfldThreadStaticAny*)instWords;
        inst->__opcode = (OpcodeEnum)597;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldaThreadStatic:
    {
        LdsfldaThreadStatic* inst = (LdsfldaThreadStatic*)instWords;
        inst->__opcode = (OpcodeEnum)598;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldThreadStaticI1:
    {
        StsfldThreadStaticI1* inst = (StsfldThreadStaticI1*)instWords;
        inst->__opcode = (OpcodeEnum)599;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldThreadStaticI2:
    {
        StsfldThreadStaticI2* inst = (StsfldThreadStaticI2*)instWords;
        inst->__opcode = (OpcodeEnum)600;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldThreadStaticI4:
    {
        StsfldThreadStaticI4* inst = (StsfldThreadStaticI4*)instWords;
        inst->__opcode = (OpcodeEnum)601;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldThreadStaticI8:
    {
        StsfldThreadStaticI8* inst = (StsfldThreadStaticI8*)instWords;
        inst->__opcode = (OpcodeEnum)602;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldThreadStaticRef:
    {
        StsfldThreadStaticRef* inst = (StsfldThreadStaticRef*)instWords;
        inst->__opcode = (OpcodeEnum)603;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldThreadStaticAny:
    {
        StsfldThreadStaticAny* inst = (StsfldThreadStaticAny*)instWords;
        inst->__opcode = (OpcodeEnum)604;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        inst->value = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StsfldThreadStaticAnyRef:
    {
        StsfldThreadStaticAnyRef* inst = (StsfldThreadStaticAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)605;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->offset = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        inst->value = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::RetI1:
    {
        RetI1* inst = (RetI1*)instWords;
        inst->__opcode = (OpcodeEnum)606;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::RetI2:
    {
        RetI2* inst = (RetI2*)instWords;
        inst->__opcode = (OpcodeEnum)607;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::Ret12:
    {
        Ret12* inst = (Ret12*)instWords;
        inst->__opcode = (OpcodeEnum)608;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::Ret16:
    {
        Ret16* inst = (Ret16*)instWords;
        inst->__opcode = (OpcodeEnum)609;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::Ret20:
    {
        Ret20* inst = (Ret20*)instWords;
        inst->__opcode = (OpcodeEnum)610;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::Ret24:
    {
        Ret24* inst = (Ret24*)instWords;
        inst->__opcode = (OpcodeEnum)611;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::Ret28:
    {
        Ret28* inst = (Ret28*)instWords;
        inst->__opcode = (OpcodeEnum)612;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::Ret32:
    {
        Ret32* inst = (Ret32*)instWords;
        inst->__opcode = (OpcodeEnum)613;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::RetAny:
    {
        RetAny* inst = (RetAny*)instWords;
        inst->__opcode = (OpcodeEnum)614;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->size = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallNativeInstance_void:
    {
        CallNativeInstance_void* inst = (CallNativeInstance_void*)instWords;
        inst->__opcode = (OpcodeEnum)615;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallNativeStatic_void:
    {
        CallNativeStatic_void* inst = (CallNativeStatic_void*)instWords;
        inst->__opcode = (OpcodeEnum)616;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallNativeInstance_ret:
    {
        CallNativeInstance_ret* inst = (CallNativeInstance_ret*)instWords;
        inst->__opcode = (OpcodeEnum)617;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallNativeStatic_ret:
    {
        CallNativeStatic_ret* inst = (CallNativeStatic_ret*)instWords;
        inst->__opcode = (OpcodeEnum)618;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallNativeInstance_ret_expand:
    {
        CallNativeInstance_ret_expand* inst = (CallNativeInstance_ret_expand*)instWords;
        inst->__opcode = (OpcodeEnum)619;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret_location_type = (uint8_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallNativeStatic_ret_expand:
    {
        CallNativeStatic_ret_expand* inst = (CallNativeStatic_ret_expand*)instWords;
        inst->__opcode = (OpcodeEnum)620;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret_location_type = (uint8_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallVirt_void:
    {
        CallVirt_void* inst = (CallVirt_void*)instWords;
        inst->__opcode = (OpcodeEnum)621;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallVirt_ret:
    {
        CallVirt_ret* inst = (CallVirt_ret*)instWords;
        inst->__opcode = (OpcodeEnum)622;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallVirt_ret_expand:
    {
        CallVirt_ret_expand* inst = (CallVirt_ret_expand*)instWords;
        inst->__opcode = (OpcodeEnum)623;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret_location_type = (uint8_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallVirtInterp_void:
    {
        CallVirtInterp_void* inst = (CallVirtInterp_void*)instWords;
        inst->__opcode = (OpcodeEnum)624;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallVirtInterp_ret:
    {
        CallVirtInterp_ret* inst = (CallVirtInterp_ret*)instWords;
        inst->__opcode = (OpcodeEnum)625;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallVirtInterp_ret_expand:
    {
        CallVirtInterp_ret_expand* inst = (CallVirtInterp_ret_expand*)instWords;
        inst->__opcode = (OpcodeEnum)626;
        inst->managed2Native_idx = instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret_location_type = (uint8_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallInterpVirtFast_void:
    {
        CallInterpVirtFast_void* inst = (CallInterpVirtFast_void*)instWords;
        inst->__opcode = (OpcodeEnum)627;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->frame_base = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallInterpVirtFast_ret:
    {
        CallInterpVirtFast_ret* inst = (CallInterpVirtFast_ret*)instWords;
        inst->__opcode = (OpcodeEnum)628;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->frame_base = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallDelegateInvoke_void:
    {
        CallDelegateInvoke_void* inst = (CallDelegateInvoke_void*)instWords;
        inst->__opcode = (OpcodeEnum)629;
        inst->invoke_param_count = (uint16_t)instData->GetArg(0).GetU32();
        inst->managed2Native_static_idx = instData->GetArg(1).GetU32();
        inst->managed2Native_instance_idx = instData->GetArg(2).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallDelegateInvoke_ret:
    {
        CallDelegateInvoke_ret* inst = (CallDelegateInvoke_ret*)instWords;
        inst->__opcode = (OpcodeEnum)630;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->invoke_param_count = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret_type_stack_object_size = (uint16_t)instData->GetArg(2).GetU32();
        inst->managed2Native_static_idx = instData->GetArg(3).GetU32();
        inst->managed2Native_instance_idx = instData->GetArg(4).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallDelegateInvoke_ret_expand:
    {
        CallDelegateInvoke_ret_expand* inst = (CallDelegateInvoke_ret_expand*)instWords;
        inst->__opcode = (OpcodeEnum)631;
        inst->ret_location_type = (uint8_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        inst->invoke_param_count = (uint16_t)instData->GetArg(2).GetU32();
        inst->managed2Native_static_idx = instData->GetArg(3).GetU32();
        inst->managed2Native_instance_idx = instData->GetArg(4).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallDelegateBeginInvoke:
    {
        CallDelegateBeginInvoke* inst = (CallDelegateBeginInvoke*)instWords;
        inst->__opcode = (OpcodeEnum)632;
        inst->result = (uint16_t)instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallDelegateEndInvoke_void:
    {
        CallDelegateEndInvoke_void* inst = (CallDelegateEndInvoke_void*)instWords;
        inst->__opcode = (OpcodeEnum)633;
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallDelegateEndInvoke_ret:
    {
        CallDelegateEndInvoke_ret* inst = (CallDelegateEndInvoke_ret*)instWords;
        inst->__opcode = (OpcodeEnum)634;
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallPInvoke_void:
    {
        CallPInvoke_void* inst = (CallPInvoke_void*)instWords;
        inst->__opcode = (OpcodeEnum)635;
        inst->managed2Native_fp_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->pinvoke_method_ptr_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallPInvoke_ret:
    {
        CallPInvoke_ret* inst = (CallPInvoke_ret*)instWords;
        inst->__opcode = (OpcodeEnum)636;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->managed2Native_fp_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->pinvoke_method_ptr_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallPInvoke_ret_expand:
    {
        CallPInvoke_ret_expand* inst = (CallPInvoke_ret_expand*)instWords;
        inst->__opcode = (OpcodeEnum)637;
        inst->ret_location_type = (uint8_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        inst->managed2Native_fp_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->pinvoke_method_ptr_idx = (uint16_t)instData->GetArg(3).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallInd_void:
    {
        CallInd_void* inst = (CallInd_void*)instWords;
        inst->__opcode = (OpcodeEnum)638;
        inst->is_method_info_pointer = (uint8_t)instData->GetArg(0).GetU32();
        inst->managed2Native_idx = instData->GetArg(1).GetU32();
        inst->managed2Native_fp_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->method_ptr = (uint16_t)instData->GetArg(3).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallInd_ret:
    {
        CallInd_ret* inst = (CallInd_ret*)instWords;
        inst->__opcode = (OpcodeEnum)639;
        inst->is_method_info_pointer = (uint8_t)instData->GetArg(0).GetU32();
        inst->managed2Native_idx = instData->GetArg(1).GetU32();
        inst->managed2Native_fp_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->method_ptr = (uint16_t)instData->GetArg(3).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallInd_ret_expand:
    {
        CallInd_ret_expand* inst = (CallInd_ret_expand*)instWords;
        inst->__opcode = (OpcodeEnum)640;
        inst->is_method_info_pointer = (uint8_t)instData->GetArg(0).GetU32();
        inst->ret_location_type = (uint8_t)instData->GetArg(1).GetU32();
        inst->managed2Native_idx = instData->GetArg(2).GetU32();
        inst->managed2Native_fp_idx = (uint16_t)instData->GetArg(3).GetU32();
        inst->method_ptr = (uint16_t)instData->GetArg(4).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::BoxRefInplace:
    {
        BoxRefInplace* inst = (BoxRefInplace*)instWords;
        inst->__opcode = (OpcodeEnum)641;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewObjInterp:
    {
        NewObjInterp* inst = (NewObjInterp*)instWords;
        inst->__opcode = (OpcodeEnum)642;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->frame_base = (uint16_t)instData->GetArg(1).GetU32();
        inst->total_params_stack_object_size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewValueTypeInterp:
    {
        NewValueTypeInterp* inst = (NewValueTypeInterp*)instWords;
        inst->__opcode = (OpcodeEnum)643;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->frame_base = (uint16_t)instData->GetArg(1).GetU32();
        inst->total_params_stack_object_size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::AllocObjectForCtor:
    {
        AllocObjectForCtor* inst = (AllocObjectForCtor*)instWords;
        inst->__opcode = (OpcodeEnum)644;
        inst->storage = (uint16_t)instData->GetArg(0).GetU32();
        inst->receiver = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::InitValueTypeForCtor:
    {
        InitValueTypeForCtor* inst = (InitValueTypeForCtor*)instWords;
        inst->__opcode = (OpcodeEnum)645;
        inst->storage = (uint16_t)instData->GetArg(0).GetU32();
        inst->receiver = (uint16_t)instData->GetArg(1).GetU32();
        inst->slot_count = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewObjAot:
    {
        NewObjAot* inst = (NewObjAot*)instWords;
        inst->__opcode = (OpcodeEnum)646;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->managed2Native_idx = instData->GetArg(1).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::NewValueTypeAot:
    {
        NewValueTypeAot* inst = (NewValueTypeAot*)instWords;
        inst->__opcode = (OpcodeEnum)647;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->managed2Native_idx = instData->GetArg(1).GetU32();
        inst->method_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->arg_idxs_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::Throw:
    {
        Throw* inst = (Throw*)instWords;
        inst->__opcode = (OpcodeEnum)648;
        inst->ex = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::Rethrow:
    {
        Rethrow* inst = (Rethrow*)instWords;
        inst->__opcode = (OpcodeEnum)649;
        break;
    }
    case OpcodeEnum::LeaveTryWithFinally:
    {
        LeaveTryWithFinally* inst = (LeaveTryWithFinally*)instWords;
        inst->__opcode = (OpcodeEnum)650;
        inst->first_finally_clause_index = (uint8_t)instData->GetArg(0).GetU32();
        inst->finally_clauses_count = (uint8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LeaveCatchWithFinally:
    {
        LeaveCatchWithFinally* inst = (LeaveCatchWithFinally*)instWords;
        inst->__opcode = (OpcodeEnum)651;
        inst->first_finally_clause_index = (uint8_t)instData->GetArg(0).GetU32();
        inst->finally_clauses_count = (uint8_t)instData->GetArg(1).GetU32();
        inst->target = (int32_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LeaveCatchWithoutFinally:
    {
        LeaveCatchWithoutFinally* inst = (LeaveCatchWithoutFinally*)instWords;
        inst->__opcode = (OpcodeEnum)652;
        inst->target = (int32_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::EndFilter:
    {
        EndFilter* inst = (EndFilter*)instWords;
        inst->__opcode = (OpcodeEnum)653;
        inst->cond = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::EndFinally:
    {
        EndFinally* inst = (EndFinally*)instWords;
        inst->__opcode = (OpcodeEnum)654;
        break;
    }
    case OpcodeEnum::EndFault:
    {
        EndFault* inst = (EndFault*)instWords;
        inst->__opcode = (OpcodeEnum)655;
        break;
    }
    case OpcodeEnum::NewDelegateFast:
    {
        NewDelegateFast* inst = (NewDelegateFast*)instWords;
        inst->__opcode = (OpcodeEnum)656;
        inst->target = (uint16_t)instData->GetArg(0).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->method_info_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::NewDelegateSlow:
    {
        NewDelegateSlow* inst = (NewDelegateSlow*)instWords;
        inst->__opcode = (OpcodeEnum)657;
        inst->target = (uint16_t)instData->GetArg(0).GetU32();
        inst->ctor_idx = (uint16_t)instData->GetArg(1).GetU32();
        inst->method_info_idx = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallNullableCtor:
    {
        CallNullableCtor* inst = (CallNullableCtor*)instWords;
        inst->__opcode = (OpcodeEnum)658;
        inst->data = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallNullableGetValueOrDefault:
    {
        CallNullableGetValueOrDefault* inst = (CallNullableGetValueOrDefault*)instWords;
        inst->__opcode = (OpcodeEnum)659;
        inst->data = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallNullableGetValue:
    {
        CallNullableGetValue* inst = (CallNullableGetValue*)instWords;
        inst->__opcode = (OpcodeEnum)660;
        inst->data = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallNullableHasValue:
    {
        CallNullableHasValue* inst = (CallNullableHasValue*)instWords;
        inst->__opcode = (OpcodeEnum)661;
        inst->data = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallArrayGetGenericValueImpl:
    {
        CallArrayGetGenericValueImpl* inst = (CallArrayGetGenericValueImpl*)instWords;
        inst->__opcode = (OpcodeEnum)662;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallArraySetGenericValueImpl:
    {
        CallArraySetGenericValueImpl* inst = (CallArraySetGenericValueImpl*)instWords;
        inst->__opcode = (OpcodeEnum)663;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->index = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallInterlockedCompareExchangeI4:
    {
        CallInterlockedCompareExchangeI4* inst = (CallInterlockedCompareExchangeI4*)instWords;
        inst->__opcode = (OpcodeEnum)664;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->location = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->comparand = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallInterlockedCompareExchangeI8:
    {
        CallInterlockedCompareExchangeI8* inst = (CallInterlockedCompareExchangeI8*)instWords;
        inst->__opcode = (OpcodeEnum)665;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->location = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->comparand = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallInterlockedCompareExchangeRef:
    {
        CallInterlockedCompareExchangeRef* inst = (CallInterlockedCompareExchangeRef*)instWords;
        inst->__opcode = (OpcodeEnum)666;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->location = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        inst->comparand = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallInterlockedExchangeI4:
    {
        CallInterlockedExchangeI4* inst = (CallInterlockedExchangeI4*)instWords;
        inst->__opcode = (OpcodeEnum)667;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->location = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallInterlockedExchangeI8:
    {
        CallInterlockedExchangeI8* inst = (CallInterlockedExchangeI8*)instWords;
        inst->__opcode = (OpcodeEnum)668;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->location = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallInterlockedExchangeRef:
    {
        CallInterlockedExchangeRef* inst = (CallInterlockedExchangeRef*)instWords;
        inst->__opcode = (OpcodeEnum)669;
        inst->ret = (uint16_t)instData->GetArg(0).GetU32();
        inst->location = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallJitHelpersUnsafeEnumCastI4:
    {
        CallJitHelpersUnsafeEnumCastI4* inst = (CallJitHelpersUnsafeEnumCastI4*)instWords;
        inst->__opcode = (OpcodeEnum)670;
        inst->enum_type = (uint8_t)instData->GetArg(0).GetU32();
        inst->src = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallJitHelpersUnsafeEnumCastI8:
    {
        CallJitHelpersUnsafeEnumCastI8* inst = (CallJitHelpersUnsafeEnumCastI8*)instWords;
        inst->__opcode = (OpcodeEnum)671;
        inst->src = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallAssemblyGetExecutingAssembly:
    {
        CallAssemblyGetExecutingAssembly* inst = (CallAssemblyGetExecutingAssembly*)instWords;
        inst->__opcode = (OpcodeEnum)672;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::CallMethodBaseGetCurrentMethod:
    {
        CallMethodBaseGetCurrentMethod* inst = (CallMethodBaseGetCurrentMethod*)instWords;
        inst->__opcode = (OpcodeEnum)673;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::CallUnityEngineVector2Ctor2:
    {
        CallUnityEngineVector2Ctor2* inst = (CallUnityEngineVector2Ctor2*)instWords;
        inst->__opcode = (OpcodeEnum)674;
        inst->x = (uint16_t)instData->GetArg(0).GetU32();
        inst->y = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallUnityEngineVector3Ctor2:
    {
        CallUnityEngineVector3Ctor2* inst = (CallUnityEngineVector3Ctor2*)instWords;
        inst->__opcode = (OpcodeEnum)675;
        inst->x = (uint16_t)instData->GetArg(0).GetU32();
        inst->y = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallUnityEngineVector3Ctor3:
    {
        CallUnityEngineVector3Ctor3* inst = (CallUnityEngineVector3Ctor3*)instWords;
        inst->__opcode = (OpcodeEnum)676;
        inst->x = (uint16_t)instData->GetArg(0).GetU32();
        inst->y = (uint16_t)instData->GetArg(1).GetU32();
        inst->z = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallUnityEngineVector4Ctor2:
    {
        CallUnityEngineVector4Ctor2* inst = (CallUnityEngineVector4Ctor2*)instWords;
        inst->__opcode = (OpcodeEnum)677;
        inst->x = (uint16_t)instData->GetArg(0).GetU32();
        inst->y = (uint16_t)instData->GetArg(1).GetU32();
        inst->z = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallUnityEngineVector4Ctor3:
    {
        CallUnityEngineVector4Ctor3* inst = (CallUnityEngineVector4Ctor3*)instWords;
        inst->__opcode = (OpcodeEnum)678;
        inst->x = (uint16_t)instData->GetArg(0).GetU32();
        inst->y = (uint16_t)instData->GetArg(1).GetU32();
        inst->z = (uint16_t)instData->GetArg(2).GetU32();
        inst->dst = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallUnityEngineVector4Ctor4:
    {
        CallUnityEngineVector4Ctor4* inst = (CallUnityEngineVector4Ctor4*)instWords;
        inst->__opcode = (OpcodeEnum)679;
        inst->x = (uint16_t)instData->GetArg(0).GetU32();
        inst->y = (uint16_t)instData->GetArg(1).GetU32();
        inst->z = (uint16_t)instData->GetArg(2).GetU32();
        inst->w = (uint16_t)instData->GetArg(3).GetU32();
        inst->dst = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallActivatorCreateInstanceValueType:
    {
        CallActivatorCreateInstanceValueType* inst = (CallActivatorCreateInstanceValueType*)instWords;
        inst->__opcode = (OpcodeEnum)680;
        inst->klass_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallActivatorCreateInstanceReferenceType:
    {
        CallActivatorCreateInstanceReferenceType* inst = (CallActivatorCreateInstanceReferenceType*)instWords;
        inst->__opcode = (OpcodeEnum)681;
        inst->type = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGetEnumLongHashCode:
    {
        CallGetEnumLongHashCode* inst = (CallGetEnumLongHashCode*)instWords;
        inst->__opcode = (OpcodeEnum)682;
        inst->value_addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::NewStringCharArray:
    {
        NewStringCharArray* inst = (NewStringCharArray*)instWords;
        inst->__opcode = (OpcodeEnum)683;
        inst->chars = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::NewStringRepeatChar:
    {
        NewStringRepeatChar* inst = (NewStringRepeatChar*)instWords;
        inst->__opcode = (OpcodeEnum)684;
        inst->ch = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->count = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewStringCharArrayRange:
    {
        NewStringCharArrayRange* inst = (NewStringCharArrayRange*)instWords;
        inst->__opcode = (OpcodeEnum)685;
        inst->chars = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->start = (uint16_t)instData->GetArg(2).GetU32();
        inst->length = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::NewNullable:
    {
        NewNullable* inst = (NewNullable*)instWords;
        inst->__opcode = (OpcodeEnum)686;
        inst->value = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewMdArrayLengths:
    {
        NewMdArrayLengths* inst = (NewMdArrayLengths*)instWords;
        inst->__opcode = (OpcodeEnum)687;
        inst->lengths = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewMdArrayLengthsBounds:
    {
        NewMdArrayLengthsBounds* inst = (NewMdArrayLengthsBounds*)instWords;
        inst->__opcode = (OpcodeEnum)688;
        inst->lengths = (uint16_t)instData->GetArg(0).GetU32();
        inst->bounds = (uint16_t)instData->GetArg(1).GetU32();
        inst->dst = (uint16_t)instData->GetArg(2).GetU32();
        inst->klass_idx = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::NewSystemObject:
    {
        NewSystemObject* inst = (NewSystemObject*)instWords;
        inst->__opcode = (OpcodeEnum)689;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::NewVector2:
    {
        NewVector2* inst = (NewVector2*)instWords;
        inst->__opcode = (OpcodeEnum)690;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->x = (uint16_t)instData->GetArg(1).GetU32();
        inst->y = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewVector3_2:
    {
        NewVector3_2* inst = (NewVector3_2*)instWords;
        inst->__opcode = (OpcodeEnum)691;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->x = (uint16_t)instData->GetArg(1).GetU32();
        inst->y = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewVector3_3:
    {
        NewVector3_3* inst = (NewVector3_3*)instWords;
        inst->__opcode = (OpcodeEnum)692;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->x = (uint16_t)instData->GetArg(1).GetU32();
        inst->y = (uint16_t)instData->GetArg(2).GetU32();
        inst->z = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::NewVector4_2:
    {
        NewVector4_2* inst = (NewVector4_2*)instWords;
        inst->__opcode = (OpcodeEnum)693;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->x = (uint16_t)instData->GetArg(1).GetU32();
        inst->y = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::NewVector4_3:
    {
        NewVector4_3* inst = (NewVector4_3*)instWords;
        inst->__opcode = (OpcodeEnum)694;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->x = (uint16_t)instData->GetArg(1).GetU32();
        inst->y = (uint16_t)instData->GetArg(2).GetU32();
        inst->z = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::NewVector4_4:
    {
        NewVector4_4* inst = (NewVector4_4*)instWords;
        inst->__opcode = (OpcodeEnum)695;
        inst->dst = (uint16_t)instData->GetArg(0).GetU32();
        inst->x = (uint16_t)instData->GetArg(1).GetU32();
        inst->y = (uint16_t)instData->GetArg(2).GetU32();
        inst->z = (uint16_t)instData->GetArg(3).GetU32();
        inst->w = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementI1:
    {
        GetMdArrayElementI1* inst = (GetMdArrayElementI1*)instWords;
        inst->__opcode = (OpcodeEnum)696;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementU1:
    {
        GetMdArrayElementU1* inst = (GetMdArrayElementU1*)instWords;
        inst->__opcode = (OpcodeEnum)697;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementI2:
    {
        GetMdArrayElementI2* inst = (GetMdArrayElementI2*)instWords;
        inst->__opcode = (OpcodeEnum)698;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementU2:
    {
        GetMdArrayElementU2* inst = (GetMdArrayElementU2*)instWords;
        inst->__opcode = (OpcodeEnum)699;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementI4:
    {
        GetMdArrayElementI4* inst = (GetMdArrayElementI4*)instWords;
        inst->__opcode = (OpcodeEnum)700;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementI8:
    {
        GetMdArrayElementI8* inst = (GetMdArrayElementI8*)instWords;
        inst->__opcode = (OpcodeEnum)701;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementN:
    {
        GetMdArrayElementN* inst = (GetMdArrayElementN*)instWords;
        inst->__opcode = (OpcodeEnum)702;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->value = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::GetMdArrayElementAddress:
    {
        GetMdArrayElementAddress* inst = (GetMdArrayElementAddress*)instWords;
        inst->__opcode = (OpcodeEnum)703;
        inst->addr = (uint16_t)instData->GetArg(0).GetU32();
        inst->arr = (uint16_t)instData->GetArg(1).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementI1:
    {
        SetMdArrayElementI1* inst = (SetMdArrayElementI1*)instWords;
        inst->__opcode = (OpcodeEnum)704;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementU1:
    {
        SetMdArrayElementU1* inst = (SetMdArrayElementU1*)instWords;
        inst->__opcode = (OpcodeEnum)705;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementI2:
    {
        SetMdArrayElementI2* inst = (SetMdArrayElementI2*)instWords;
        inst->__opcode = (OpcodeEnum)706;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementU2:
    {
        SetMdArrayElementU2* inst = (SetMdArrayElementU2*)instWords;
        inst->__opcode = (OpcodeEnum)707;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementI4:
    {
        SetMdArrayElementI4* inst = (SetMdArrayElementI4*)instWords;
        inst->__opcode = (OpcodeEnum)708;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementI8:
    {
        SetMdArrayElementI8* inst = (SetMdArrayElementI8*)instWords;
        inst->__opcode = (OpcodeEnum)709;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementRef:
    {
        SetMdArrayElementRef* inst = (SetMdArrayElementRef*)instWords;
        inst->__opcode = (OpcodeEnum)710;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementN:
    {
        SetMdArrayElementN* inst = (SetMdArrayElementN*)instWords;
        inst->__opcode = (OpcodeEnum)711;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::SetMdArrayElementWriteBarrierN:
    {
        SetMdArrayElementWriteBarrierN* inst = (SetMdArrayElementWriteBarrierN*)instWords;
        inst->__opcode = (OpcodeEnum)712;
        inst->arr = (uint16_t)instData->GetArg(0).GetU32();
        inst->length_idxs = (uint16_t)instData->GetArg(1).GetU32();
        inst->ele = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::LdfldAny_L:
    {
        LdfldAny_L* inst = (LdfldAny_L*)instWords;
        inst->__opcode = (OpcodeEnum)713;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = instData->GetArg(2).GetU32();
        inst->size = instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::LdvfldAny_L:
    {
        LdvfldAny_L* inst = (LdvfldAny_L*)instWords;
        inst->__opcode = (OpcodeEnum)714;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = instData->GetArg(2).GetU32();
        inst->size = instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::Ldflda_L:
    {
        Ldflda_L* inst = (Ldflda_L*)instWords;
        inst->__opcode = (OpcodeEnum)715;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldRef_L:
    {
        StfldRef_L* inst = (StfldRef_L*)instWords;
        inst->__opcode = (OpcodeEnum)716;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StfldAny_L:
    {
        StfldAny_L* inst = (StfldAny_L*)instWords;
        inst->__opcode = (OpcodeEnum)717;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = instData->GetArg(2).GetU32();
        inst->size = instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::StfldAnyRef_L:
    {
        StfldAnyRef_L* inst = (StfldAnyRef_L*)instWords;
        inst->__opcode = (OpcodeEnum)718;
        inst->obj = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->offset = instData->GetArg(2).GetU32();
        inst->size = instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_0:
    {
        CallGeneralStatic_v_0* inst = (CallGeneralStatic_v_0*)instWords;
        inst->__opcode = (OpcodeEnum)719;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i1_0:
    {
        CallGeneralStatic_i1_0* inst = (CallGeneralStatic_i1_0*)instWords;
        inst->__opcode = (OpcodeEnum)720;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u1_0:
    {
        CallGeneralStatic_u1_0* inst = (CallGeneralStatic_u1_0*)instWords;
        inst->__opcode = (OpcodeEnum)721;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i2_0:
    {
        CallGeneralStatic_i2_0* inst = (CallGeneralStatic_i2_0*)instWords;
        inst->__opcode = (OpcodeEnum)722;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u2_0:
    {
        CallGeneralStatic_u2_0* inst = (CallGeneralStatic_u2_0*)instWords;
        inst->__opcode = (OpcodeEnum)723;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i4_0:
    {
        CallGeneralStatic_i4_0* inst = (CallGeneralStatic_i4_0*)instWords;
        inst->__opcode = (OpcodeEnum)724;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i8_0:
    {
        CallGeneralStatic_i8_0* inst = (CallGeneralStatic_i8_0*)instWords;
        inst->__opcode = (OpcodeEnum)725;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f4_0:
    {
        CallGeneralStatic_f4_0* inst = (CallGeneralStatic_f4_0*)instWords;
        inst->__opcode = (OpcodeEnum)726;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f8_0:
    {
        CallGeneralStatic_f8_0* inst = (CallGeneralStatic_f8_0*)instWords;
        inst->__opcode = (OpcodeEnum)727;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->ret = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i1_1:
    {
        CallGeneralStatic_v_i1_1* inst = (CallGeneralStatic_v_i1_1*)instWords;
        inst->__opcode = (OpcodeEnum)728;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i1_i1_1:
    {
        CallGeneralStatic_i1_i1_1* inst = (CallGeneralStatic_i1_i1_1*)instWords;
        inst->__opcode = (OpcodeEnum)729;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i1_2:
    {
        CallGeneralStatic_v_i1_2* inst = (CallGeneralStatic_v_i1_2*)instWords;
        inst->__opcode = (OpcodeEnum)730;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i1_i1_2:
    {
        CallGeneralStatic_i1_i1_2* inst = (CallGeneralStatic_i1_i1_2*)instWords;
        inst->__opcode = (OpcodeEnum)731;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i1_3:
    {
        CallGeneralStatic_v_i1_3* inst = (CallGeneralStatic_v_i1_3*)instWords;
        inst->__opcode = (OpcodeEnum)732;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i1_i1_3:
    {
        CallGeneralStatic_i1_i1_3* inst = (CallGeneralStatic_i1_i1_3*)instWords;
        inst->__opcode = (OpcodeEnum)733;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i1_4:
    {
        CallGeneralStatic_v_i1_4* inst = (CallGeneralStatic_v_i1_4*)instWords;
        inst->__opcode = (OpcodeEnum)734;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i1_i1_4:
    {
        CallGeneralStatic_i1_i1_4* inst = (CallGeneralStatic_i1_i1_4*)instWords;
        inst->__opcode = (OpcodeEnum)735;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u1_1:
    {
        CallGeneralStatic_v_u1_1* inst = (CallGeneralStatic_v_u1_1*)instWords;
        inst->__opcode = (OpcodeEnum)736;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u1_u1_1:
    {
        CallGeneralStatic_u1_u1_1* inst = (CallGeneralStatic_u1_u1_1*)instWords;
        inst->__opcode = (OpcodeEnum)737;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u1_2:
    {
        CallGeneralStatic_v_u1_2* inst = (CallGeneralStatic_v_u1_2*)instWords;
        inst->__opcode = (OpcodeEnum)738;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u1_u1_2:
    {
        CallGeneralStatic_u1_u1_2* inst = (CallGeneralStatic_u1_u1_2*)instWords;
        inst->__opcode = (OpcodeEnum)739;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u1_3:
    {
        CallGeneralStatic_v_u1_3* inst = (CallGeneralStatic_v_u1_3*)instWords;
        inst->__opcode = (OpcodeEnum)740;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u1_u1_3:
    {
        CallGeneralStatic_u1_u1_3* inst = (CallGeneralStatic_u1_u1_3*)instWords;
        inst->__opcode = (OpcodeEnum)741;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u1_4:
    {
        CallGeneralStatic_v_u1_4* inst = (CallGeneralStatic_v_u1_4*)instWords;
        inst->__opcode = (OpcodeEnum)742;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u1_u1_4:
    {
        CallGeneralStatic_u1_u1_4* inst = (CallGeneralStatic_u1_u1_4*)instWords;
        inst->__opcode = (OpcodeEnum)743;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i2_1:
    {
        CallGeneralStatic_v_i2_1* inst = (CallGeneralStatic_v_i2_1*)instWords;
        inst->__opcode = (OpcodeEnum)744;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i2_i2_1:
    {
        CallGeneralStatic_i2_i2_1* inst = (CallGeneralStatic_i2_i2_1*)instWords;
        inst->__opcode = (OpcodeEnum)745;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i2_2:
    {
        CallGeneralStatic_v_i2_2* inst = (CallGeneralStatic_v_i2_2*)instWords;
        inst->__opcode = (OpcodeEnum)746;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i2_i2_2:
    {
        CallGeneralStatic_i2_i2_2* inst = (CallGeneralStatic_i2_i2_2*)instWords;
        inst->__opcode = (OpcodeEnum)747;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i2_3:
    {
        CallGeneralStatic_v_i2_3* inst = (CallGeneralStatic_v_i2_3*)instWords;
        inst->__opcode = (OpcodeEnum)748;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i2_i2_3:
    {
        CallGeneralStatic_i2_i2_3* inst = (CallGeneralStatic_i2_i2_3*)instWords;
        inst->__opcode = (OpcodeEnum)749;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i2_4:
    {
        CallGeneralStatic_v_i2_4* inst = (CallGeneralStatic_v_i2_4*)instWords;
        inst->__opcode = (OpcodeEnum)750;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i2_i2_4:
    {
        CallGeneralStatic_i2_i2_4* inst = (CallGeneralStatic_i2_i2_4*)instWords;
        inst->__opcode = (OpcodeEnum)751;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u2_1:
    {
        CallGeneralStatic_v_u2_1* inst = (CallGeneralStatic_v_u2_1*)instWords;
        inst->__opcode = (OpcodeEnum)752;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u2_u2_1:
    {
        CallGeneralStatic_u2_u2_1* inst = (CallGeneralStatic_u2_u2_1*)instWords;
        inst->__opcode = (OpcodeEnum)753;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u2_2:
    {
        CallGeneralStatic_v_u2_2* inst = (CallGeneralStatic_v_u2_2*)instWords;
        inst->__opcode = (OpcodeEnum)754;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u2_u2_2:
    {
        CallGeneralStatic_u2_u2_2* inst = (CallGeneralStatic_u2_u2_2*)instWords;
        inst->__opcode = (OpcodeEnum)755;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u2_3:
    {
        CallGeneralStatic_v_u2_3* inst = (CallGeneralStatic_v_u2_3*)instWords;
        inst->__opcode = (OpcodeEnum)756;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u2_u2_3:
    {
        CallGeneralStatic_u2_u2_3* inst = (CallGeneralStatic_u2_u2_3*)instWords;
        inst->__opcode = (OpcodeEnum)757;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_u2_4:
    {
        CallGeneralStatic_v_u2_4* inst = (CallGeneralStatic_v_u2_4*)instWords;
        inst->__opcode = (OpcodeEnum)758;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_u2_u2_4:
    {
        CallGeneralStatic_u2_u2_4* inst = (CallGeneralStatic_u2_u2_4*)instWords;
        inst->__opcode = (OpcodeEnum)759;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i4_1:
    {
        CallGeneralStatic_v_i4_1* inst = (CallGeneralStatic_v_i4_1*)instWords;
        inst->__opcode = (OpcodeEnum)760;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i4_i4_1:
    {
        CallGeneralStatic_i4_i4_1* inst = (CallGeneralStatic_i4_i4_1*)instWords;
        inst->__opcode = (OpcodeEnum)761;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i4_2:
    {
        CallGeneralStatic_v_i4_2* inst = (CallGeneralStatic_v_i4_2*)instWords;
        inst->__opcode = (OpcodeEnum)762;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i4_i4_2:
    {
        CallGeneralStatic_i4_i4_2* inst = (CallGeneralStatic_i4_i4_2*)instWords;
        inst->__opcode = (OpcodeEnum)763;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i4_3:
    {
        CallGeneralStatic_v_i4_3* inst = (CallGeneralStatic_v_i4_3*)instWords;
        inst->__opcode = (OpcodeEnum)764;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i4_i4_3:
    {
        CallGeneralStatic_i4_i4_3* inst = (CallGeneralStatic_i4_i4_3*)instWords;
        inst->__opcode = (OpcodeEnum)765;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i4_4:
    {
        CallGeneralStatic_v_i4_4* inst = (CallGeneralStatic_v_i4_4*)instWords;
        inst->__opcode = (OpcodeEnum)766;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i4_i4_4:
    {
        CallGeneralStatic_i4_i4_4* inst = (CallGeneralStatic_i4_i4_4*)instWords;
        inst->__opcode = (OpcodeEnum)767;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i8_1:
    {
        CallGeneralStatic_v_i8_1* inst = (CallGeneralStatic_v_i8_1*)instWords;
        inst->__opcode = (OpcodeEnum)768;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i8_i8_1:
    {
        CallGeneralStatic_i8_i8_1* inst = (CallGeneralStatic_i8_i8_1*)instWords;
        inst->__opcode = (OpcodeEnum)769;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i8_2:
    {
        CallGeneralStatic_v_i8_2* inst = (CallGeneralStatic_v_i8_2*)instWords;
        inst->__opcode = (OpcodeEnum)770;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i8_i8_2:
    {
        CallGeneralStatic_i8_i8_2* inst = (CallGeneralStatic_i8_i8_2*)instWords;
        inst->__opcode = (OpcodeEnum)771;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i8_3:
    {
        CallGeneralStatic_v_i8_3* inst = (CallGeneralStatic_v_i8_3*)instWords;
        inst->__opcode = (OpcodeEnum)772;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i8_i8_3:
    {
        CallGeneralStatic_i8_i8_3* inst = (CallGeneralStatic_i8_i8_3*)instWords;
        inst->__opcode = (OpcodeEnum)773;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_i8_4:
    {
        CallGeneralStatic_v_i8_4* inst = (CallGeneralStatic_v_i8_4*)instWords;
        inst->__opcode = (OpcodeEnum)774;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_i8_i8_4:
    {
        CallGeneralStatic_i8_i8_4* inst = (CallGeneralStatic_i8_i8_4*)instWords;
        inst->__opcode = (OpcodeEnum)775;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f4_1:
    {
        CallGeneralStatic_v_f4_1* inst = (CallGeneralStatic_v_f4_1*)instWords;
        inst->__opcode = (OpcodeEnum)776;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f4_f4_1:
    {
        CallGeneralStatic_f4_f4_1* inst = (CallGeneralStatic_f4_f4_1*)instWords;
        inst->__opcode = (OpcodeEnum)777;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f4_2:
    {
        CallGeneralStatic_v_f4_2* inst = (CallGeneralStatic_v_f4_2*)instWords;
        inst->__opcode = (OpcodeEnum)778;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f4_f4_2:
    {
        CallGeneralStatic_f4_f4_2* inst = (CallGeneralStatic_f4_f4_2*)instWords;
        inst->__opcode = (OpcodeEnum)779;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f4_3:
    {
        CallGeneralStatic_v_f4_3* inst = (CallGeneralStatic_v_f4_3*)instWords;
        inst->__opcode = (OpcodeEnum)780;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f4_f4_3:
    {
        CallGeneralStatic_f4_f4_3* inst = (CallGeneralStatic_f4_f4_3*)instWords;
        inst->__opcode = (OpcodeEnum)781;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f4_4:
    {
        CallGeneralStatic_v_f4_4* inst = (CallGeneralStatic_v_f4_4*)instWords;
        inst->__opcode = (OpcodeEnum)782;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f4_f4_4:
    {
        CallGeneralStatic_f4_f4_4* inst = (CallGeneralStatic_f4_f4_4*)instWords;
        inst->__opcode = (OpcodeEnum)783;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f8_1:
    {
        CallGeneralStatic_v_f8_1* inst = (CallGeneralStatic_v_f8_1*)instWords;
        inst->__opcode = (OpcodeEnum)784;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f8_f8_1:
    {
        CallGeneralStatic_f8_f8_1* inst = (CallGeneralStatic_f8_f8_1*)instWords;
        inst->__opcode = (OpcodeEnum)785;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f8_2:
    {
        CallGeneralStatic_v_f8_2* inst = (CallGeneralStatic_v_f8_2*)instWords;
        inst->__opcode = (OpcodeEnum)786;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f8_f8_2:
    {
        CallGeneralStatic_f8_f8_2* inst = (CallGeneralStatic_f8_f8_2*)instWords;
        inst->__opcode = (OpcodeEnum)787;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f8_3:
    {
        CallGeneralStatic_v_f8_3* inst = (CallGeneralStatic_v_f8_3*)instWords;
        inst->__opcode = (OpcodeEnum)788;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f8_f8_3:
    {
        CallGeneralStatic_f8_f8_3* inst = (CallGeneralStatic_f8_f8_3*)instWords;
        inst->__opcode = (OpcodeEnum)789;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_v_f8_4:
    {
        CallGeneralStatic_v_f8_4* inst = (CallGeneralStatic_v_f8_4*)instWords;
        inst->__opcode = (OpcodeEnum)790;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralStatic_f8_f8_4:
    {
        CallGeneralStatic_f8_f8_4* inst = (CallGeneralStatic_f8_f8_4*)instWords;
        inst->__opcode = (OpcodeEnum)791;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(1).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_0:
    {
        CallGeneralInstance_v_0* inst = (CallGeneralInstance_v_0*)instWords;
        inst->__opcode = (OpcodeEnum)792;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i1_0:
    {
        CallGeneralInstance_i1_0* inst = (CallGeneralInstance_i1_0*)instWords;
        inst->__opcode = (OpcodeEnum)793;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u1_0:
    {
        CallGeneralInstance_u1_0* inst = (CallGeneralInstance_u1_0*)instWords;
        inst->__opcode = (OpcodeEnum)794;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i2_0:
    {
        CallGeneralInstance_i2_0* inst = (CallGeneralInstance_i2_0*)instWords;
        inst->__opcode = (OpcodeEnum)795;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u2_0:
    {
        CallGeneralInstance_u2_0* inst = (CallGeneralInstance_u2_0*)instWords;
        inst->__opcode = (OpcodeEnum)796;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i4_0:
    {
        CallGeneralInstance_i4_0* inst = (CallGeneralInstance_i4_0*)instWords;
        inst->__opcode = (OpcodeEnum)797;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i8_0:
    {
        CallGeneralInstance_i8_0* inst = (CallGeneralInstance_i8_0*)instWords;
        inst->__opcode = (OpcodeEnum)798;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f4_0:
    {
        CallGeneralInstance_f4_0* inst = (CallGeneralInstance_f4_0*)instWords;
        inst->__opcode = (OpcodeEnum)799;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f8_0:
    {
        CallGeneralInstance_f8_0* inst = (CallGeneralInstance_f8_0*)instWords;
        inst->__opcode = (OpcodeEnum)800;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->ret = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i1_1:
    {
        CallGeneralInstance_v_i1_1* inst = (CallGeneralInstance_v_i1_1*)instWords;
        inst->__opcode = (OpcodeEnum)801;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i1_i1_1:
    {
        CallGeneralInstance_i1_i1_1* inst = (CallGeneralInstance_i1_i1_1*)instWords;
        inst->__opcode = (OpcodeEnum)802;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i1_2:
    {
        CallGeneralInstance_v_i1_2* inst = (CallGeneralInstance_v_i1_2*)instWords;
        inst->__opcode = (OpcodeEnum)803;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i1_i1_2:
    {
        CallGeneralInstance_i1_i1_2* inst = (CallGeneralInstance_i1_i1_2*)instWords;
        inst->__opcode = (OpcodeEnum)804;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i1_3:
    {
        CallGeneralInstance_v_i1_3* inst = (CallGeneralInstance_v_i1_3*)instWords;
        inst->__opcode = (OpcodeEnum)805;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i1_i1_3:
    {
        CallGeneralInstance_i1_i1_3* inst = (CallGeneralInstance_i1_i1_3*)instWords;
        inst->__opcode = (OpcodeEnum)806;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i1_4:
    {
        CallGeneralInstance_v_i1_4* inst = (CallGeneralInstance_v_i1_4*)instWords;
        inst->__opcode = (OpcodeEnum)807;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i1_i1_4:
    {
        CallGeneralInstance_i1_i1_4* inst = (CallGeneralInstance_i1_i1_4*)instWords;
        inst->__opcode = (OpcodeEnum)808;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u1_1:
    {
        CallGeneralInstance_v_u1_1* inst = (CallGeneralInstance_v_u1_1*)instWords;
        inst->__opcode = (OpcodeEnum)809;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u1_u1_1:
    {
        CallGeneralInstance_u1_u1_1* inst = (CallGeneralInstance_u1_u1_1*)instWords;
        inst->__opcode = (OpcodeEnum)810;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u1_2:
    {
        CallGeneralInstance_v_u1_2* inst = (CallGeneralInstance_v_u1_2*)instWords;
        inst->__opcode = (OpcodeEnum)811;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u1_u1_2:
    {
        CallGeneralInstance_u1_u1_2* inst = (CallGeneralInstance_u1_u1_2*)instWords;
        inst->__opcode = (OpcodeEnum)812;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u1_3:
    {
        CallGeneralInstance_v_u1_3* inst = (CallGeneralInstance_v_u1_3*)instWords;
        inst->__opcode = (OpcodeEnum)813;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u1_u1_3:
    {
        CallGeneralInstance_u1_u1_3* inst = (CallGeneralInstance_u1_u1_3*)instWords;
        inst->__opcode = (OpcodeEnum)814;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u1_4:
    {
        CallGeneralInstance_v_u1_4* inst = (CallGeneralInstance_v_u1_4*)instWords;
        inst->__opcode = (OpcodeEnum)815;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u1_u1_4:
    {
        CallGeneralInstance_u1_u1_4* inst = (CallGeneralInstance_u1_u1_4*)instWords;
        inst->__opcode = (OpcodeEnum)816;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i2_1:
    {
        CallGeneralInstance_v_i2_1* inst = (CallGeneralInstance_v_i2_1*)instWords;
        inst->__opcode = (OpcodeEnum)817;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i2_i2_1:
    {
        CallGeneralInstance_i2_i2_1* inst = (CallGeneralInstance_i2_i2_1*)instWords;
        inst->__opcode = (OpcodeEnum)818;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i2_2:
    {
        CallGeneralInstance_v_i2_2* inst = (CallGeneralInstance_v_i2_2*)instWords;
        inst->__opcode = (OpcodeEnum)819;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i2_i2_2:
    {
        CallGeneralInstance_i2_i2_2* inst = (CallGeneralInstance_i2_i2_2*)instWords;
        inst->__opcode = (OpcodeEnum)820;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i2_3:
    {
        CallGeneralInstance_v_i2_3* inst = (CallGeneralInstance_v_i2_3*)instWords;
        inst->__opcode = (OpcodeEnum)821;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i2_i2_3:
    {
        CallGeneralInstance_i2_i2_3* inst = (CallGeneralInstance_i2_i2_3*)instWords;
        inst->__opcode = (OpcodeEnum)822;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i2_4:
    {
        CallGeneralInstance_v_i2_4* inst = (CallGeneralInstance_v_i2_4*)instWords;
        inst->__opcode = (OpcodeEnum)823;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i2_i2_4:
    {
        CallGeneralInstance_i2_i2_4* inst = (CallGeneralInstance_i2_i2_4*)instWords;
        inst->__opcode = (OpcodeEnum)824;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u2_1:
    {
        CallGeneralInstance_v_u2_1* inst = (CallGeneralInstance_v_u2_1*)instWords;
        inst->__opcode = (OpcodeEnum)825;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u2_u2_1:
    {
        CallGeneralInstance_u2_u2_1* inst = (CallGeneralInstance_u2_u2_1*)instWords;
        inst->__opcode = (OpcodeEnum)826;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u2_2:
    {
        CallGeneralInstance_v_u2_2* inst = (CallGeneralInstance_v_u2_2*)instWords;
        inst->__opcode = (OpcodeEnum)827;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u2_u2_2:
    {
        CallGeneralInstance_u2_u2_2* inst = (CallGeneralInstance_u2_u2_2*)instWords;
        inst->__opcode = (OpcodeEnum)828;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u2_3:
    {
        CallGeneralInstance_v_u2_3* inst = (CallGeneralInstance_v_u2_3*)instWords;
        inst->__opcode = (OpcodeEnum)829;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u2_u2_3:
    {
        CallGeneralInstance_u2_u2_3* inst = (CallGeneralInstance_u2_u2_3*)instWords;
        inst->__opcode = (OpcodeEnum)830;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_u2_4:
    {
        CallGeneralInstance_v_u2_4* inst = (CallGeneralInstance_v_u2_4*)instWords;
        inst->__opcode = (OpcodeEnum)831;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_u2_u2_4:
    {
        CallGeneralInstance_u2_u2_4* inst = (CallGeneralInstance_u2_u2_4*)instWords;
        inst->__opcode = (OpcodeEnum)832;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i4_1:
    {
        CallGeneralInstance_v_i4_1* inst = (CallGeneralInstance_v_i4_1*)instWords;
        inst->__opcode = (OpcodeEnum)833;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i4_i4_1:
    {
        CallGeneralInstance_i4_i4_1* inst = (CallGeneralInstance_i4_i4_1*)instWords;
        inst->__opcode = (OpcodeEnum)834;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i4_2:
    {
        CallGeneralInstance_v_i4_2* inst = (CallGeneralInstance_v_i4_2*)instWords;
        inst->__opcode = (OpcodeEnum)835;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i4_i4_2:
    {
        CallGeneralInstance_i4_i4_2* inst = (CallGeneralInstance_i4_i4_2*)instWords;
        inst->__opcode = (OpcodeEnum)836;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i4_3:
    {
        CallGeneralInstance_v_i4_3* inst = (CallGeneralInstance_v_i4_3*)instWords;
        inst->__opcode = (OpcodeEnum)837;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i4_i4_3:
    {
        CallGeneralInstance_i4_i4_3* inst = (CallGeneralInstance_i4_i4_3*)instWords;
        inst->__opcode = (OpcodeEnum)838;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i4_4:
    {
        CallGeneralInstance_v_i4_4* inst = (CallGeneralInstance_v_i4_4*)instWords;
        inst->__opcode = (OpcodeEnum)839;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i4_i4_4:
    {
        CallGeneralInstance_i4_i4_4* inst = (CallGeneralInstance_i4_i4_4*)instWords;
        inst->__opcode = (OpcodeEnum)840;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i8_1:
    {
        CallGeneralInstance_v_i8_1* inst = (CallGeneralInstance_v_i8_1*)instWords;
        inst->__opcode = (OpcodeEnum)841;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i8_i8_1:
    {
        CallGeneralInstance_i8_i8_1* inst = (CallGeneralInstance_i8_i8_1*)instWords;
        inst->__opcode = (OpcodeEnum)842;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i8_2:
    {
        CallGeneralInstance_v_i8_2* inst = (CallGeneralInstance_v_i8_2*)instWords;
        inst->__opcode = (OpcodeEnum)843;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i8_i8_2:
    {
        CallGeneralInstance_i8_i8_2* inst = (CallGeneralInstance_i8_i8_2*)instWords;
        inst->__opcode = (OpcodeEnum)844;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i8_3:
    {
        CallGeneralInstance_v_i8_3* inst = (CallGeneralInstance_v_i8_3*)instWords;
        inst->__opcode = (OpcodeEnum)845;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i8_i8_3:
    {
        CallGeneralInstance_i8_i8_3* inst = (CallGeneralInstance_i8_i8_3*)instWords;
        inst->__opcode = (OpcodeEnum)846;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_i8_4:
    {
        CallGeneralInstance_v_i8_4* inst = (CallGeneralInstance_v_i8_4*)instWords;
        inst->__opcode = (OpcodeEnum)847;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_i8_i8_4:
    {
        CallGeneralInstance_i8_i8_4* inst = (CallGeneralInstance_i8_i8_4*)instWords;
        inst->__opcode = (OpcodeEnum)848;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f4_1:
    {
        CallGeneralInstance_v_f4_1* inst = (CallGeneralInstance_v_f4_1*)instWords;
        inst->__opcode = (OpcodeEnum)849;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f4_f4_1:
    {
        CallGeneralInstance_f4_f4_1* inst = (CallGeneralInstance_f4_f4_1*)instWords;
        inst->__opcode = (OpcodeEnum)850;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f4_2:
    {
        CallGeneralInstance_v_f4_2* inst = (CallGeneralInstance_v_f4_2*)instWords;
        inst->__opcode = (OpcodeEnum)851;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f4_f4_2:
    {
        CallGeneralInstance_f4_f4_2* inst = (CallGeneralInstance_f4_f4_2*)instWords;
        inst->__opcode = (OpcodeEnum)852;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f4_3:
    {
        CallGeneralInstance_v_f4_3* inst = (CallGeneralInstance_v_f4_3*)instWords;
        inst->__opcode = (OpcodeEnum)853;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f4_f4_3:
    {
        CallGeneralInstance_f4_f4_3* inst = (CallGeneralInstance_f4_f4_3*)instWords;
        inst->__opcode = (OpcodeEnum)854;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f4_4:
    {
        CallGeneralInstance_v_f4_4* inst = (CallGeneralInstance_v_f4_4*)instWords;
        inst->__opcode = (OpcodeEnum)855;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f4_f4_4:
    {
        CallGeneralInstance_f4_f4_4* inst = (CallGeneralInstance_f4_f4_4*)instWords;
        inst->__opcode = (OpcodeEnum)856;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f8_1:
    {
        CallGeneralInstance_v_f8_1* inst = (CallGeneralInstance_v_f8_1*)instWords;
        inst->__opcode = (OpcodeEnum)857;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f8_f8_1:
    {
        CallGeneralInstance_f8_f8_1* inst = (CallGeneralInstance_f8_f8_1*)instWords;
        inst->__opcode = (OpcodeEnum)858;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->ret = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f8_2:
    {
        CallGeneralInstance_v_f8_2* inst = (CallGeneralInstance_v_f8_2*)instWords;
        inst->__opcode = (OpcodeEnum)859;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f8_f8_2:
    {
        CallGeneralInstance_f8_f8_2* inst = (CallGeneralInstance_f8_f8_2*)instWords;
        inst->__opcode = (OpcodeEnum)860;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->ret = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f8_3:
    {
        CallGeneralInstance_v_f8_3* inst = (CallGeneralInstance_v_f8_3*)instWords;
        inst->__opcode = (OpcodeEnum)861;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f8_f8_3:
    {
        CallGeneralInstance_f8_f8_3* inst = (CallGeneralInstance_f8_f8_3*)instWords;
        inst->__opcode = (OpcodeEnum)862;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->ret = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_v_f8_4:
    {
        CallGeneralInstance_v_f8_4* inst = (CallGeneralInstance_v_f8_4*)instWords;
        inst->__opcode = (OpcodeEnum)863;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        break;
    }
    case OpcodeEnum::CallGeneralInstance_f8_f8_4:
    {
        CallGeneralInstance_f8_f8_4* inst = (CallGeneralInstance_f8_f8_4*)instWords;
        inst->__opcode = (OpcodeEnum)864;
        inst->method_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->self = (uint16_t)instData->GetArg(1).GetU32();
        inst->param0 = (uint16_t)instData->GetArg(2).GetU32();
        inst->param1 = (uint16_t)instData->GetArg(3).GetU32();
        inst->param2 = (uint16_t)instData->GetArg(4).GetU32();
        inst->param3 = (uint16_t)instData->GetArg(5).GetU32();
        inst->ret = (uint16_t)instData->GetArg(6).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirectI1:
    {
        LdsfldDirectI1* inst = (LdsfldDirectI1*)instWords;
        inst->__opcode = (OpcodeEnum)865;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirectU1:
    {
        LdsfldDirectU1* inst = (LdsfldDirectU1*)instWords;
        inst->__opcode = (OpcodeEnum)866;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirectI2:
    {
        LdsfldDirectI2* inst = (LdsfldDirectI2*)instWords;
        inst->__opcode = (OpcodeEnum)867;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirectU2:
    {
        LdsfldDirectU2* inst = (LdsfldDirectU2*)instWords;
        inst->__opcode = (OpcodeEnum)868;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirectI4:
    {
        LdsfldDirectI4* inst = (LdsfldDirectI4*)instWords;
        inst->__opcode = (OpcodeEnum)869;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirectI8:
    {
        LdsfldDirectI8* inst = (LdsfldDirectI8*)instWords;
        inst->__opcode = (OpcodeEnum)870;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirect8:
    {
        LdsfldDirect8* inst = (LdsfldDirect8*)instWords;
        inst->__opcode = (OpcodeEnum)871;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirect12:
    {
        LdsfldDirect12* inst = (LdsfldDirect12*)instWords;
        inst->__opcode = (OpcodeEnum)872;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirect16:
    {
        LdsfldDirect16* inst = (LdsfldDirect16*)instWords;
        inst->__opcode = (OpcodeEnum)873;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldaDirect:
    {
        LdsfldaDirect* inst = (LdsfldaDirect*)instWords;
        inst->__opcode = (OpcodeEnum)874;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::LdsfldDirectAny:
    {
        LdsfldDirectAny* inst = (LdsfldDirectAny*)instWords;
        inst->__opcode = (OpcodeEnum)875;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->dst = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirectI1:
    {
        StsfldDirectI1* inst = (StsfldDirectI1*)instWords;
        inst->__opcode = (OpcodeEnum)876;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirectI2:
    {
        StsfldDirectI2* inst = (StsfldDirectI2*)instWords;
        inst->__opcode = (OpcodeEnum)877;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirectI4:
    {
        StsfldDirectI4* inst = (StsfldDirectI4*)instWords;
        inst->__opcode = (OpcodeEnum)878;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirectI8:
    {
        StsfldDirectI8* inst = (StsfldDirectI8*)instWords;
        inst->__opcode = (OpcodeEnum)879;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirectRef:
    {
        StsfldDirectRef* inst = (StsfldDirectRef*)instWords;
        inst->__opcode = (OpcodeEnum)880;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirect8:
    {
        StsfldDirect8* inst = (StsfldDirect8*)instWords;
        inst->__opcode = (OpcodeEnum)881;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirect12:
    {
        StsfldDirect12* inst = (StsfldDirect12*)instWords;
        inst->__opcode = (OpcodeEnum)882;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirect16:
    {
        StsfldDirect16* inst = (StsfldDirect16*)instWords;
        inst->__opcode = (OpcodeEnum)883;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirectAny:
    {
        StsfldDirectAny* inst = (StsfldDirectAny*)instWords;
        inst->__opcode = (OpcodeEnum)884;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }
    case OpcodeEnum::StsfldDirectAnyRef:
    {
        StsfldDirectAnyRef* inst = (StsfldDirectAnyRef*)instWords;
        inst->__opcode = (OpcodeEnum)885;
        inst->addr_idx = (uint16_t)instData->GetArg(0).GetU32();
        inst->value = (uint16_t)instData->GetArg(1).GetU32();
        inst->size = (uint16_t)instData->GetArg(2).GetU32();
        break;
    }

        //!!!}}WRITE_INSTRUCTION_TO_BYTES
    }
}
} // namespace ir
} // namespace interp
} // namespace hybridclr