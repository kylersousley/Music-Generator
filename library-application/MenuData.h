#ifndef _MENUDATA_H_
#define _MENUDATA_H_
#include <string>
#include <iostream>
#include <map>
#include "ActionFunctionData.h"

class MenuData {
    public:
    MenuData();
    void addAction(const ActionFunctionData& function);
    bool actionExists(const std::string& name) const;
    const ActionFunctionData& getAction(const std::string& name);
    void printActionHelp(std::ostream& out) const;

    protected:
    bool actionExistsAux(const std::string& name) const;
    const std::string actionPrefix(const std::string& name) const;

    private:
    std::map<std::string, ActionFunctionData> mCommand_to_function;
};


#endif /* _MENUDATA_H_ */