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

#include "Assembly.h"

#include <cstring>
#include <iostream>
#include <vector>

#include "os/File.h"
#include "utils/MemoryMappedFile.h"
#include "vm/Assembly.h"
#include "vm/Image.h"
#include "vm/Class.h"
#include "vm/String.h"
#include "vm/MetadataLock.h"
#include "vm/MetadataCache.h"

#include "Image.h"
#include "TokenUtil.h"
#include "MetadataIndex.h"
#include "MetadataUtil.h"
#include "MemberResolve.h"
#include "../profiler/Profiler.h"
#include "ConsistentAOTHomologousImage.h"
#include "SuperSetAOTHomologousImage.h"
#include "../utils/ExceptionUtil.h"
#include "../utils/MemoryUtil.h"
#include "../utils/StringUtil.h"
#include "../utils/ExceptionUtil.h"
#include "../interop/Il2CppApi.h"

namespace hybridclr
{
namespace metadata
{

const char* g_placeHolderAssemblies[] = {
#include "../generated/AssemblyManifest.inc"
    nullptr,
};

std::vector<Il2CppAssembly*> s_placeHolderAssembies;

#if ENABLE_PLACEHOLDER_DLL == 1

static const char* CreateAssemblyNameWithoutExt(const char* assemblyName)
{
    const char* extStr = std::strstr(assemblyName, ".dll");
    if (extStr)
    {
        size_t nameLen = extStr - assemblyName;
        char* name = (char*)HYBRIDCLR_MALLOC(nameLen + 1);
        std::strncpy(name, assemblyName, nameLen);
        name[nameLen] = '\0';
        return name;
    }
    else
    {
        return utils::StringUtil::CopyString(assemblyName);
    }
}

static Il2CppAssembly* CreatePlaceHolderAssembly(const char* assemblyName)
{
    auto ass = new (HYBRIDCLR_MALLOC_ZERO(sizeof(Il2CppAssembly))) Il2CppAssembly;
    auto image2 = new (HYBRIDCLR_MALLOC_ZERO(sizeof(Il2CppImage))) Il2CppImage;
    ass->image = image2;
    ass->image->name = utils::StringUtil::CopyString(assemblyName);
    ass->image->nameNoExt = ass->aname.name = CreateAssemblyNameWithoutExt(assemblyName);
    image2->assembly = ass;
    s_placeHolderAssembies.push_back(ass);
    return ass;
}

static Il2CppAssembly* FindPlaceHolderAssembly(const char* assemblyNameNoExt)
{
    for (Il2CppAssembly* ass : s_placeHolderAssembies)
    {
        if (std::strcmp(ass->image->nameNoExt, assemblyNameNoExt) == 0)
        {
            return ass;
        }
    }
    return nullptr;
}
#else
static Il2CppAssembly* FindPlaceHolderAssembly(const char* assemblyNameNoExt)
{
    return nullptr;
}
#endif

void Assembly::InitializePlaceHolderAssemblies()
{
    for (const char** ptrPlaceHolderName = g_placeHolderAssemblies; *ptrPlaceHolderName; ++ptrPlaceHolderName)
    {
        const char* nameWithExtension = utils::StringUtil::ConcatNewString(*ptrPlaceHolderName, ".dll");
        Il2CppAssembly* placeHolderAss = CreatePlaceHolderAssembly(nameWithExtension);
        HYBRIDCLR_FREE((void*)nameWithExtension);
        interop::Il2CppApi::RegisterInterpreterAssembly(placeHolderAss);
    }
}

static void RunModuleInitializer(Il2CppImage* image)
{
    Il2CppClass* moduleKlass = il2cpp::vm::Image::ClassFromName(image, "", "<Module>");
    if (!moduleKlass)
    {
        return;
    }
    il2cpp::vm::Runtime::ClassInit(moduleKlass);
}

Il2CppAssembly* Assembly::LoadFromBytes(const void* assemblyData, uint64_t length, const void* rawSymbolStoreBytes, uint64_t rawSymbolStoreLength)
{
    Il2CppAssembly* ass = Create((const byte*)assemblyData, length, (const byte*)rawSymbolStoreBytes, rawSymbolStoreLength);
    RunModuleInitializer(ass->image);
    return ass;
}

Il2CppAssembly* Assembly::Create(const byte* assemblyData, uint64_t length, const byte* rawSymbolStoreBytes, uint64_t rawSymbolStoreLength)
{
    il2cpp::os::FastAutoLock lock(&il2cpp::vm::g_MetadataLock);

    if (!assemblyData)
    {
        utils::ExceptionUtil::RaiseArgumentNullException("rawAssembly is null");
    }

    uint32_t imageId = InterpreterImage::AllocImageIndex((uint32_t)length);
    if (imageId == kInvalidImageIndex)
    {
        utils::ExceptionUtil::RaiseExecutionEngineException("InterpreterImage::AllocImageIndex failed");
    }
    InterpreterImage* image = new InterpreterImage(imageId);

    assemblyData = (const byte*)utils::MemoryUtil::CopyBytes(assemblyData, length);
    HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(profiler::MemoryTag::PeImage, (int64_t)length);
    HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(profiler::CounterId::ImageCount, 1);

    LoadImageErrorCode err;
    {
        HYBRIDCLR_INTERNAL_PROFILER_TIMING_SCOPE(profiler::CounterId::LoadImageTimeNs);
        err = image->Load(assemblyData, (size_t)length);
        if (err != LoadImageErrorCode::OK)
        {
            TEMP_FORMAT(errMsg, "LoadImageErrorCode:%d", (int)err);
            utils::ExceptionUtil::RaiseBadImageFormatException(errMsg);
            // when load a bad image, mean a fatal error. we don't clean image on purpose.
        }

        if (rawSymbolStoreBytes)
        {
            rawSymbolStoreBytes = (const byte*)utils::MemoryUtil::CopyBytes(rawSymbolStoreBytes, rawSymbolStoreLength);
            HYBRIDCLR_INTERNAL_PROFILER_ADD_GAUGE(profiler::CounterId::PdbBytes, (int64_t)rawSymbolStoreLength);
            err = image->LoadPDB(rawSymbolStoreBytes, (size_t)rawSymbolStoreLength);
            if (err != LoadImageErrorCode::OK)
            {
                TEMP_FORMAT(errMsg, "LoadPDB Error:%d", (int)err);
                utils::ExceptionUtil::RaiseBadImageFormatException(errMsg);
            }
        }
    }

    TbAssembly data = image->GetMetaReader().ReadAssembly(1);
    const char* nameNoExt = image->GetStringFromRawIndex(data.name);

    Il2CppAssembly* ass;
    Il2CppImage* image2;
    if ((ass = FindPlaceHolderAssembly(nameNoExt)) != nullptr)
    {
        if (ass->token)
        {
            utils::ExceptionUtil::RaiseExecutionEngineException("reloading placeholder assembly is not supported!");
        }
        image2 = ass->image;
        // Reflection can retain the placeholder's name pointers before its DLL is loaded.
    }
    else
    {
        ass = new (HYBRIDCLR_MALLOC_ZERO(sizeof(Il2CppAssembly))) Il2CppAssembly;
        image2 = new (HYBRIDCLR_MALLOC_ZERO(sizeof(Il2CppImage))) Il2CppImage;
    }

    const bool isPlaceholder = image2->name != nullptr;
    image->InitBasic(image2);
    image->BuildIl2CppAssembly(ass);
    ass->image = image2;

    image->BuildIl2CppImage(image2);
    if (isPlaceholder)
    {
        ass->aname.name = image2->nameNoExt;
    }
    else
    {
        image2->name = utils::StringUtil::ConcatNewString(ass->aname.name, ".dll");
        image2->nameNoExt = ass->aname.name;
    }
    image2->assembly = ass;

    image->InitRuntimeMetadatas();

    interop::Il2CppApi::RegisterInterpreterAssembly(ass);
    return ass;
}

LoadImageErrorCode Assembly::LoadMetadataForAOTAssembly(const void* dllBytes, uint32_t dllSize, HomologousImageMode mode)
{
    il2cpp::os::FastAutoLock lock(&il2cpp::vm::g_MetadataLock);

    AOTHomologousImage* image = nullptr;
    switch (mode)
    {
    case HomologousImageMode::CONSISTENT:
        image = new ConsistentAOTHomologousImage();
        break;
    case HomologousImageMode::SUPERSET:
        image = new SuperSetAOTHomologousImage();
        break;
    default:
        return LoadImageErrorCode::INVALID_HOMOLOGOUS_MODE;
    }

    LoadImageErrorCode err = image->Load((byte*)utils::MemoryUtil::CopyBytes(dllBytes, dllSize), dllSize);
    if (err == LoadImageErrorCode::OK)
        HYBRIDCLR_INTERNAL_PROFILER_RECORD_ALLOC(profiler::MemoryTag::PeImage, (int64_t)dllSize);
    if (err != LoadImageErrorCode::OK)
    {
        delete image;
        return err;
    }

    ICliMetaReader* metaReader = &image->GetMetaReader();
    TbAssembly data = metaReader->ReadAssembly(1);
    const char* assName = metaReader->GetStringFromRawIndex(data.name);
    const Il2CppAssembly* aotAss = il2cpp::vm::Assembly::GetLoadedAssembly(assName);
    // FIXME. not free memory.
    if (!aotAss)
    {
        delete image;
        return LoadImageErrorCode::AOT_ASSEMBLY_NOT_FIND;
    }
    if (MetadataUtil::IsInterpreterImage(aotAss->image))
    {
        delete image;
        return LoadImageErrorCode::HOMOLOGOUS_ONLY_SUPPORT_AOT_ASSEMBLY;
    }
    image->SetTargetAssembly(aotAss);
    if (AOTHomologousImage::FindImageByAssemblyLocked(image->GetTargetAssembly(), lock))
    {
        return LoadImageErrorCode::HOMOLOGOUS_ASSEMBLY_HAS_BEEN_LOADED;
    }
    image->InitRuntimeMetadatas();
    AOTHomologousImage::RegisterLocked(image, lock);
    return LoadImageErrorCode::OK;
}

Image* Assembly::GetUnderlyingInterpreterImage(const MethodInfo* methodInfo)
{
    if (MetadataUtil::IsInterpreterMethod(methodInfo))
    {
        return InterpreterImage::GetImage(methodInfo->klass);
    }
    else
    {
        return (metadata::Image*)AOTHomologousImage::FindImageByAssembly(methodInfo->klass->rank ? il2cpp_defaults.corlib->assembly
                                                                                                                      : methodInfo->klass->image->assembly);
    }
}

} // namespace metadata
} // namespace hybridclr
