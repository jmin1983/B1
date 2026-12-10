//
// B1GEMDataManager.cpp
//
// Library: B1GEM
// Package: B1GEM
// Module:  B1GEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1GEM.h"
#include "B1GEMDataManager.h"

#include <B1SECS2/B1SECS2Data.h>

#include <cstdlib>

using namespace BnD;

auto B1GEMDataManager::createOriginalData(B1SECS2DataBase::INDEX index) const -> std::shared_ptr<B1SECS2Data>
{
#define CREATE_GEM_DATA(d) case B1SECS2DataBase::INDEX_##d: return std::make_shared<B1GEMData##d>()
#define CREATE_GEM_SPECIFIC_DATA(d) case B1SECS2DataBase::INDEX_##d: return create##d()
    switch (index) {
        CREATE_GEM_DATA(ACKC5);
        CREATE_GEM_DATA(ACKC6);
        CREATE_GEM_DATA(ACKC10);
        CREATE_GEM_DATA(ALCD);
        CREATE_GEM_DATA(ALED);
        CREATE_GEM_DATA(CEED);
        CREATE_GEM_DATA(CENAME);
        CREATE_GEM_DATA(CEPACK);
        CREATE_GEM_DATA(COMMACK);
        CREATE_GEM_DATA(CPACK);
        CREATE_GEM_DATA(CPNAME);
        CREATE_GEM_DATA(DATAID);
        CREATE_GEM_DATA(DRACK);
        CREATE_GEM_DATA(DVVALNAME);
        CREATE_GEM_DATA(EAC);
        CREATE_GEM_DATA(ERACK);
        CREATE_GEM_DATA(HCACK);
        CREATE_GEM_DATA(LRACK);
        CREATE_GEM_DATA(OBJSPEC);
        CREATE_GEM_DATA(OFLACK);
        CREATE_GEM_DATA(ONLACK);
        CREATE_GEM_DATA(RCMD);
        CREATE_GEM_DATA(TEXT);
        CREATE_GEM_DATA(TIACK);
        CREATE_GEM_DATA(TID);
        CREATE_GEM_DATA(TIME);
        CREATE_GEM_DATA(UNITS);

        CREATE_GEM_SPECIFIC_DATA(ALID);
        CREATE_GEM_SPECIFIC_DATA(ALTX);
        CREATE_GEM_SPECIFIC_DATA(CEID);
        CREATE_GEM_SPECIFIC_DATA(ECID);
        CREATE_GEM_SPECIFIC_DATA(ECNAME);
        CREATE_GEM_SPECIFIC_DATA(MDLN);
        CREATE_GEM_SPECIFIC_DATA(RPTID);
        CREATE_GEM_SPECIFIC_DATA(SOFTREV);
        CREATE_GEM_SPECIFIC_DATA(SVID);
        CREATE_GEM_SPECIFIC_DATA(SVNAME);
        CREATE_GEM_SPECIFIC_DATA(VID);
        default:
            break;
    }
    return nullptr;
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createALID() const
{
    return std::make_shared<B1GEMDataALID>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createALTX() const
{
    return std::make_shared<B1GEMDataALTX>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createCEID() const
{
    return std::make_shared<B1GEMDataCEID>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createECID() const
{
    return std::make_shared<B1GEMDataECID>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createECNAME() const
{
    return std::make_shared<B1GEMDataECNAME>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createMDLN() const
{
    return std::make_shared<B1GEMDataMDLN>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createRPTID() const
{
    return std::make_shared<B1GEMDataRPTID>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createSOFTREV() const
{
    return std::make_shared<B1GEMDataSOFTREV>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createSVID() const
{
    return std::make_shared<B1GEMDataSVID>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createSVNAME() const
{
    return std::make_shared<B1GEMDataSVNAME>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::createVID() const
{
    return std::make_shared<B1GEMDataVID>();
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::newDataNumber(B1SECS2DataBase::INDEX index, int64 value) const
{
    auto data = getNewData(index);
    if (nullptr == data) {
        return data;
    }
    switch (data->format()) {
        case B1SECS2Consts::DATA_FORMAT_BIN:
            static_cast<B1SECS2DataBIN*>(data.get())->setData(static_cast<uint8>(value));
            break;
        case B1SECS2Consts::DATA_FORMAT_BOOL:
            static_cast<B1SECS2DataBOOL*>(data.get())->setData(value != 0);
            break;
        case B1SECS2Consts::DATA_FORMAT_UINT8:
            static_cast<B1SECS2DataUINT8*>(data.get())->setData(static_cast<uint8>(value));
            break;
        case B1SECS2Consts::DATA_FORMAT_UINT16:
            static_cast<B1SECS2DataUINT16*>(data.get())->setData(static_cast<uint16>(value));
            break;
        case B1SECS2Consts::DATA_FORMAT_UINT32:
            static_cast<B1SECS2DataUINT32*>(data.get())->setData(static_cast<uint32>(value));
            break;
        case B1SECS2Consts::DATA_FORMAT_ASCII:
            static_cast<B1SECS2DataASCII*>(data.get())->setData(B1String::formatAs("%lld", static_cast<long long>(value)));
            break;
        default:
            B1LOG("number not supported: index[%d], format[%d]", index, data->format());
            assert(false);
            break;
    }
    return data;
}

std::shared_ptr<B1SECS2Data> B1GEMDataManager::newDataText(B1SECS2DataBase::INDEX index, const B1String& text) const
{
    auto data = getNewData(index);
    if (nullptr == data) {
        return data;
    }
    if (data->isFormatASCII()) {
        static_cast<B1SECS2DataASCII*>(data.get())->setData(text.copy());
        return data;
    }
    return newDataNumber(index, atoll(text.cString()));
}

bool B1GEMDataManager::toNumber(const B1SECS2Data* data, int64* value)
{
    switch (data->format()) {
        case B1SECS2Consts::DATA_FORMAT_BIN: {
            const auto& bin = static_cast<const B1SECS2DataBIN*>(data)->data();
            *value = bin.empty() ? 0 : bin.front();
            return true;
        }
        case B1SECS2Consts::DATA_FORMAT_BOOL:
            *value = static_cast<const B1SECS2DataBOOL*>(data)->data() ? 1 : 0;
            return true;
        case B1SECS2Consts::DATA_FORMAT_UINT8:
            *value = static_cast<const B1SECS2DataUINT8*>(data)->data();
            return true;
        case B1SECS2Consts::DATA_FORMAT_UINT16:
            *value = static_cast<const B1SECS2DataUINT16*>(data)->data();
            return true;
        case B1SECS2Consts::DATA_FORMAT_UINT32:
            *value = static_cast<const B1SECS2DataUINT32*>(data)->data();
            return true;
        default:
            break;
    }
    return false;
}

bool B1GEMDataManager::toText(const B1SECS2Data* data, B1String* text)
{
    if (data->isFormatASCII()) {
        *text = static_cast<const B1SECS2DataASCII*>(data)->data().copy();
        return true;
    }
    int64 value = 0;
    if (toNumber(data, &value) != true) {
        return false;
    }
    text->format("%lld", static_cast<long long>(value));
    return true;
}
