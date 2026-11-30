#pragma once

#define ASSET_ASSIGNMENT_OPERATORS_DECL(_TYPE) \
_TYPE() = default;						   \
_TYPE(const _TYPE& aOther);				   \
_TYPE(_TYPE&& aOther) noexcept;			   \
_TYPE& operator=(_TYPE aOther) noexcept;   \
~_TYPE();

#define ASSET_ASSIGNMENT_OPERATORS_IMPL(_TYPE) \
_TYPE::~_TYPE()	{ if (myData) myData->DecreaseRefCount(); }\
_TYPE::_TYPE(const _TYPE& aOther) \
	: myGuid(aOther.myGuid), myData(aOther.myData) \
{ \
	if (myData) myData->IncreaseRefCount();\
} \
_TYPE::_TYPE(_TYPE&& aOther) noexcept \
	: myGuid(aOther.myGuid), myData(std::exchange(aOther.myData, nullptr)) \
{} \
_TYPE& _TYPE::operator=(_TYPE aOther) noexcept	\
{												\
	std::swap(myGuid, aOther.myGuid);			\
	std::swap(myData, aOther.myData);			\
	return *this;								\
}