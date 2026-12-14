#pragma once

struct MethodInfo;

namespace hybridclr
{
namespace interp
{

struct BasicBlock;
struct InterpMethodInfo;

class IRDiagnostics
{
public:
    static void Dump(const MethodInfo* method, const InterpMethodInfo& imi,
                     const BasicBlock* entry);
};

} // namespace interp
} // namespace hybridclr
