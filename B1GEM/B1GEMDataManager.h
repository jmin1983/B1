//
// B1GEMDataManager.h
//
// Library: B1GEM
// Package: B1GEM
// Module:  B1GEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#ifndef _B1GEM_DATA_MANAGER_H
#define _B1GEM_DATA_MANAGER_H

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <B1SECS2/B1SECS2DataManager.h>

#include <B1GEM/B1GEMDataDictionary.h>

#define IMPL_GEM_DATA_FUNCTION(t, d)\
    std::shared_ptr<t##d> getNew##d() const\
    { return std::dynamic_pointer_cast<t##d>(getNewData(B1SECS2DataBase::INDEX_##d)); }\
    const t##d* getData##d(const B1SECS2DataBase& secs2Data) const\
    { return static_cast<const t##d*>(secs2Data.data().get()); }

namespace BnD {
    class B1GEMDataManager : public B1SECS2DataManager {
    protected:
        virtual std::shared_ptr<B1SECS2Data> createOriginalData(B1SECS2DataBase::INDEX index) const override;  //  a site overrides this to change any other item.
    protected:
        virtual std::shared_ptr<B1SECS2Data> createALID() const;
        virtual std::shared_ptr<B1SECS2Data> createALTX() const;
        virtual std::shared_ptr<B1SECS2Data> createCEID() const;
        virtual std::shared_ptr<B1SECS2Data> createECID() const;
        virtual std::shared_ptr<B1SECS2Data> createECNAME() const;
        virtual std::shared_ptr<B1SECS2Data> createMDLN() const;
        virtual std::shared_ptr<B1SECS2Data> createRPTID() const;
        virtual std::shared_ptr<B1SECS2Data> createSOFTREV() const;
        virtual std::shared_ptr<B1SECS2Data> createSVID() const;
        virtual std::shared_ptr<B1SECS2Data> createSVNAME() const;
        virtual std::shared_ptr<B1SECS2Data> createVID() const;
    public:
        std::shared_ptr<B1SECS2Data> newDataNumber(B1SECS2DataBase::INDEX index, int64 value) const;    //  the value set in the format of the site.
        std::shared_ptr<B1SECS2Data> newDataText(B1SECS2DataBase::INDEX index, const B1String& text) const;
        static bool toNumber(const B1SECS2Data* data, int64* value);    //  false if the format is not a number.
        static bool toText(const B1SECS2Data* data, B1String* text);    //  ASCII as it is, a number in decimal.
    public:
#define IMPL_GEM_DATA_FUNCTION_BASE(d) IMPL_GEM_DATA_FUNCTION(B1GEMData, d)
        IMPL_GEM_DATA_FUNCTION_BASE(ACKC5);
        IMPL_GEM_DATA_FUNCTION_BASE(ACKC6);
        IMPL_GEM_DATA_FUNCTION_BASE(ACKC10);
        IMPL_GEM_DATA_FUNCTION_BASE(ALCD);
        IMPL_GEM_DATA_FUNCTION_BASE(ALED);
        IMPL_GEM_DATA_FUNCTION_BASE(CEED);
        IMPL_GEM_DATA_FUNCTION_BASE(CENAME);
        IMPL_GEM_DATA_FUNCTION_BASE(CEPACK);
        IMPL_GEM_DATA_FUNCTION_BASE(COMMACK);
        IMPL_GEM_DATA_FUNCTION_BASE(CPACK);
        IMPL_GEM_DATA_FUNCTION_BASE(CPNAME);
        IMPL_GEM_DATA_FUNCTION_BASE(DATAID);
        IMPL_GEM_DATA_FUNCTION_BASE(DRACK);
        IMPL_GEM_DATA_FUNCTION_BASE(DVVALNAME);
        IMPL_GEM_DATA_FUNCTION_BASE(EAC);
        IMPL_GEM_DATA_FUNCTION_BASE(ERACK);
        IMPL_GEM_DATA_FUNCTION_BASE(HCACK);
        IMPL_GEM_DATA_FUNCTION_BASE(LRACK);
        IMPL_GEM_DATA_FUNCTION_BASE(OBJSPEC);
        IMPL_GEM_DATA_FUNCTION_BASE(OFLACK);
        IMPL_GEM_DATA_FUNCTION_BASE(ONLACK);
        IMPL_GEM_DATA_FUNCTION_BASE(RCMD);
        IMPL_GEM_DATA_FUNCTION_BASE(TEXT);
        IMPL_GEM_DATA_FUNCTION_BASE(TIACK);
        IMPL_GEM_DATA_FUNCTION_BASE(TID);
        IMPL_GEM_DATA_FUNCTION_BASE(TIME);
        IMPL_GEM_DATA_FUNCTION_BASE(UNITS);
    };
}   //  !BnD

#endif  // !_B1GEM_DATA_MANAGER_H
