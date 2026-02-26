#include "ModelStore.h"

#include <cassert>
#include <DxLib.h>

namespace
{
    const std::string kFolderPath = "Data/Model/";
    const std::string kFileExtension = ".mv1";
}

ModelStore::ModelStore()
{

}

ModelStore& ModelStore::GetInstance()
{
    static ModelStore instance;
    return instance;
}

void ModelStore::Init()
{

}

void ModelStore::End()
{
    for (auto& handle : m_handleMap)
    {
        MV1DeleteModel(handle.second);
    }

    m_handleMap.clear();
}

void ModelStore::AddModel(const std::string& modelName)
{
    // 既に追加されてたら何もしない
    if (m_handleMap.contains(modelName)) return;

    int handle = MV1LoadModel((kFolderPath + modelName + kFileExtension).c_str());
    assert(handle != -1 && "指定のパスのモデルがなかったよ");
    m_handleMap[modelName] = handle;
}

void ModelStore::DeleteModel(const std::string& modelName)
{
    assert(m_handleMap.contains(modelName) && "指定された名前のモデルは読み込んでない");

    MV1DeleteModel(m_handleMap[modelName]);
}

void ModelStore::ClearHandle()
{
    // InitModelでもいいが、このStore以外にも個別でモデルを読み込んでいるかもしれないのでやめとく

    for (auto& handle : m_handleMap)
    {
        MV1DeleteModel(handle.second);
    }

    m_handleMap.clear();
}

const int ModelStore::DupilicateHandle(const std::string& modelName)
{
    assert(m_handleMap.contains(modelName) && "指定された名前のモデルは読み込んでない");

    return MV1DuplicateModel(m_handleMap[modelName]);
}