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

#include "IRTransformer.h"

#include "metadata/ArrayMetadata.h"

#include "../../metadata/Assembly.h"
#include "../../metadata/MethodBodyHolder.h"
#include "../../profiler/Profiler.h"
#include "../../utils/ExceptionUtil.h"

namespace hybridclr
{
namespace interp
{

InterpMethodInfo* IRTransformer::Transform(const MethodInfo* methodInfo)
{
    metadata::Image* image = metadata::Assembly::GetUnderlyingInterpreterImage(methodInfo);
    IL2CPP_ASSERT(image);

    uint32_t token = methodInfo->token;
    if (token == 0 && methodInfo->klass->byval_arg.type == IL2CPP_TYPE_SZARRAY)
    {
        if (const MethodInfo* definition = il2cpp::metadata::ArrayMetadata::GetGenericArrayMethod(methodInfo->name))
            token = definition->token;
    }
    metadata::MethodBody* methodBody = token != 0 ? image->GetMethodBody(token) : nullptr;
    metadata::MethodBodyHolder methodBodyHolder(methodBody);
    if (methodBody == nullptr || methodBody->ilcodes == nullptr)
    {
        TEMP_FORMAT(errMsg, "Method body is null. %s.%s::%s", methodInfo->klass->namespaze, methodInfo->klass->name, methodInfo->name);
        utils::ExceptionUtil::RaiseExecutionEngineException(errMsg);
    }

    TemporaryMemoryArena pool;
    MethodIR ir(image, methodInfo, *methodBody, pool);
    ir.BuildFromIL();
    return ir.BuildInterpMethodInfo();
}

} // namespace interp
} // namespace hybridclr
