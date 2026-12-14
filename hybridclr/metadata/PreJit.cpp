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

#include "PreJit.h"

#include "vm/Class.h"

#include "MetadataUtil.h"
#include "InterpreterImage.h"
#include "AOTHomologousImage.h"

#include "../interp/Interpreter.h"
#include "../interp/InterpMethodInfoPublish.h"
#include "../interp/MethodBridge.h"

namespace hybridclr
{
namespace metadata
{
int32_t PreJitMethod0(const MethodInfo* methodInfo);

int32_t PreJit::PreJitClass(Il2CppReflectionType* type)
{
    if (metadata::MetadataUtil::HasNotInstantiatedGenericType(type->type))
    {
        return false;
    }
    Il2CppClass* klass = il2cpp::vm::Class::FromIl2CppType(type->type, false);
    if (!klass)
    {
        return false;
    }
    metadata::Image* image = metadata::InterpreterImage::GetImage(klass->image);
    if (!image)
    {
        image = (metadata::Image*)metadata::AOTHomologousImage::FindImageByAssembly(klass->rank ? il2cpp_defaults.corlib->assembly : klass->image->assembly);
        if (!image)
        {
            return false;
        }
    }
    il2cpp::vm::Class::SetupMethods(klass);
    for (uint16_t i = 0; i < klass->method_count; i++)
    {
        const MethodInfo* methodInfo = klass->methods[i];
        PreJitMethod0(methodInfo);
    }
    return true;
}

int32_t PreJitMethod0(const MethodInfo* methodInfo)
{
    if (!interp::MethodBridge::HasInterpreterILBody(methodInfo))
    {
        return false;
    }
    if (methodInfo->klass->is_generic)
    {
        return false;
    }
    if (!methodInfo->is_inflated)
    {
        if (methodInfo->is_generic)
        {
            return false;
        }
    }
    else
    {
        const Il2CppGenericMethod* genericMethod = methodInfo->genericMethod;
        if (metadata::MetadataUtil::HasNotInstantiatedGenericType(genericMethod->context.class_inst) ||
            metadata::MetadataUtil::HasNotInstantiatedGenericType(genericMethod->context.method_inst))
        {
            return false;
        }
    }

    return interp::InterpMethodInfoPublish::Acquire(methodInfo) != nullptr;
}

int32_t PreJit::PreJitMethod(Il2CppReflectionMethod* method)
{
    return PreJitMethod0(method->method);
}
} // namespace metadata
} // namespace hybridclr
