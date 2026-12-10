//
// B1UniqueID.cpp
//
// Library: B1Base
// Package: B1Base
// Module:  B1Base
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1Base.h"
#include "B1UniqueID.h"
#include "B1SystemUtil.h"

using namespace BnD;

B1UniqueID::B1UniqueID()
    : _fp(nullptr)
    , _filePath()
    , _lock()
    , _lastID(-1)
    , _range()
{
}

B1UniqueID::~B1UniqueID()
{
    finalize();
}

bool B1UniqueID::implReadLastID(int64* lastID)
{
    *lastID = -1;
    if (B1SystemUtil::isFileExist(_filePath) != true) {
        return true;
    }
    FILE* fp = fopen(_filePath.cString(), "rb");
    if (nullptr == fp) {
        return false;
    }
    if (fread(lastID, sizeof(*lastID), 1, fp) == 0) {
        *lastID = -1;
    }
    fclose(fp);
    return true;
}

bool B1UniqueID::implWriteLastID(int64 lastID)
{
    if (nullptr == _fp) {
        _fp = fopen(_filePath.cString(), "wb");
        if (nullptr == _fp) {
            return false;
        }
    }
    fseek(_fp, 0, SEEK_SET);
    if (1 != fwrite(&lastID, sizeof(lastID), 1, _fp)) {
        return false;
    }
    fflush(_fp);
    return true;
}

bool B1UniqueID::initializeID(int64 begin, int64 end)
{
    if (begin > end) {
        return false;
    }
    B1AutoLock al(_lock);
    _range.first = begin;
    _range.second = end;
    int64 lastID = -1;
    if (implReadLastID(&lastID) != true) {
        return false;
    }
    if (lastID < begin || lastID >= end) {
        lastID = begin;
    }
    _lastID = lastID;
    implWriteLastID(_lastID);
    return true;
}

bool B1UniqueID::initialize(int64 begin, int64 end, const B1String& dirPath, const B1String& fileName)
{
    if (_fp != nullptr) {
        return false;
    }
    _filePath = dirPath + "/" + fileName;
    if (B1SystemUtil::isFileExist(_filePath) != true) {
        B1SystemUtil::createDirectory(dirPath);
    }
    if (initializeID(begin, end) != true) {
        return false;
    }
    return _fp != nullptr;
}

void B1UniqueID::finalize()
{
    if (_fp) {
        fclose(_fp);
        _fp = nullptr;
    }
}

int64 B1UniqueID::generateNextID()
{
    int64 nextID = -1;
    {
        B1AutoLock al(_lock);
        if (++_lastID >= _range.second) {
            _lastID = _range.first;
        }
        if (implWriteLastID(_lastID) != true) {
            return -1;
        }
        nextID = _lastID;
    }
    return nextID;
}

bool B1UniqueID::isInRange(int64 id) const
{
    return _range.first <= id && id < _range.second;
}
