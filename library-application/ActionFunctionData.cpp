#include "ActionFunctionData.h"

ActionFunctionData::ActionFunctionData()
    : mCommand(""), mFunction(nullptr), mDescription(""), mPrefixLength(0) {
    }

ActionFunctionData::ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description)
    : mCommand(name), mFunction(function), mDescription(description), mPrefixLength(0) {
    }

ActionFunctionData::ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description, const int prefix_length)
    : mCommand(name), mFunction(function), mDescription(description), mPrefixLength(prefix_length) {
    }

const std::string& ActionFunctionData::getName() const {
    return mCommand;
}

ActionFunctionData::ActionFunctionType ActionFunctionData::getFunction() const {
    return mFunction;
}

const std::string& ActionFunctionData::getDescription() const {
    return mDescription;
}

int ActionFunctionData::getPrefixLength() const {
    return mPrefixLength;
}

void ActionFunctionData::setName(const std::string& name) {
    mCommand = name;
}

void ActionFunctionData::setFunction(ActionFunctionType function) {
    mFunction = function;
}

void ActionFunctionData::setDescription(const std::string& description) {
    mDescription = description;
}

void ActionFunctionData::setPrefixLength(const int length) {
    mPrefixLength = length;
}