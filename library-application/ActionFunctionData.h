#ifndef _ACTIONFUNCTIONDATA_H_
#define _ACTIONFUNCTIONDATA_H_
#include <string>
#include <memory>
#include <iostream>
//#include "ApplicationData.h"

class ApplicationData;

class ActionFunctionData {
    public:
    typedef void (*ActionFunctionType)(ApplicationData&);

    ActionFunctionData();
    ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description);
    ActionFunctionData(const std::string& name, const ActionFunctionType& function, const std::string& description, const int prefix_length);
    const std::string& getName() const;
    ActionFunctionType getFunction() const;
    const std::string& getDescription() const;
    int getPrefixLength() const;
    void setName(const std::string& name);
    void setFunction(ActionFunctionType function);
    void setDescription(const std::string& description);
    void setPrefixLength(const int length);

    private:
    std::string mCommand;
    ActionFunctionType mFunction;
    std::string mDescription;
    int mPrefixLength;

};



#endif /* _ACTIONFUNCTIONDATA_H_ */