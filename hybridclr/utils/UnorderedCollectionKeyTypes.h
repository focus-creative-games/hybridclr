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

#pragma once
#include "../CommonDef.h"

#include "utils/StringUtils.h"
#include "utils/HashUtils.h"

namespace hybridclr
{
namespace utils
{
struct NamespaceAndName
{
    const char* namespaze;
    const char* name;
};

struct NamespaceAndNameHash
{
    size_t operator()(const NamespaceAndName& pair) const
    {
        size_t h = il2cpp::utils::StringUtils::Hash(pair.namespaze);
        h = il2cpp::utils::HashUtils::Combine(h, il2cpp::utils::StringUtils::Hash(pair.name));
        return h;
    }
};

struct NamespaceAndNameEquals
{
    bool operator()(const NamespaceAndName& p1, const NamespaceAndName& p2) const
    {
        return !std::strcmp(p1.namespaze, p2.namespaze) && !std::strcmp(p1.name, p2.name);
    }
};

struct NamespaceAndNameAndMethod
{
    const char* namespaze;
    const char* name;
    const char* method;
};

struct NamespaceAndNameAndMethodHash
{
    size_t operator()(const NamespaceAndNameAndMethod& pair) const
    {
        size_t h = il2cpp::utils::StringUtils::Hash(pair.namespaze);
        h = il2cpp::utils::HashUtils::Combine(h, il2cpp::utils::StringUtils::Hash(pair.name));
        h = il2cpp::utils::HashUtils::Combine(h, il2cpp::utils::StringUtils::Hash(pair.method));
        return h;
    }
};

struct NamespaceAndNameAndMethodEquals
{
    bool operator()(const NamespaceAndNameAndMethod& p1, const NamespaceAndNameAndMethod& p2) const
    {
        return !std::strcmp(p1.namespaze, p2.namespaze) && !std::strcmp(p1.name, p2.name) && !std::strcmp(p1.method, p2.method);
    }
};
} // namespace utils
} // namespace hybridclr