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

#include "Runtime.h"

#include "vm/Exception.h"
#include "vm/String.h"
#include "vm/Assembly.h"
#include "vm/Class.h"
#include "vm/Object.h"
#include "vm/Reflection.h"
#include "icalls/mscorlib/System.Reflection/Assembly.h"

#include "RuntimeApi.h"
#include "./metadata/MetadataPool.h"
#include "./metadata/Assembly.h"
#include "./interp/MethodBridge.h"
#include "./interp/transform/IRTransformer.h"
#include "./profiler/ProfilerApi.h"

namespace hybridclr
{

void Runtime::Initialize()
{
    RuntimeApi::RegisterInternalCalls();
    profiler::ProfilerApi::RegisterInternalCalls();

    metadata::MetadataPool::Initialize();
    metadata::InterpreterImage::Initialize();
    metadata::Assembly::InitializePlaceHolderAssemblies();
    
    interp::MethodBridge::Initialize();
    interp::IRTransformer::InitializeInstinctHandlers();
}
} // namespace hybridclr