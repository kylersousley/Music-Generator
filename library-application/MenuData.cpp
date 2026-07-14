#include "MenuData.h"

MenuData::MenuData() {}

bool MenuData::actionExistsAux(const std::string& name) const {
    if (mCommand_to_function.find(name) != mCommand_to_function.end()) {
        return true;
    } else {
        return false;
    }
}

const std::string MenuData::actionPrefix(const std::string& name) const {
    std::map<std::string, ActionFunctionData>::const_iterator m;
    for (m = mCommand_to_function.begin(); m != mCommand_to_function.end(); m++) {
        if (m->second.getPrefixLength() > 0) {
            if(name.substr(0, m->second.getPrefixLength()) == m->first) {
                return m->first;
            }
        }
    }
    return "";
}

void MenuData::addAction(const ActionFunctionData& function) {
    if (!actionExists(function.getName())) {
        mCommand_to_function[function.getName()] = function;
    }
}

bool MenuData::actionExists(const std::string& name) const {
    if (actionExistsAux(name) || actionExistsAux(actionPrefix(name))) {
        return true;
    } else {
        return false;
    }
}

const ActionFunctionData& MenuData::getAction(const std::string& name) {
    if (actionExistsAux(name)) {
        return mCommand_to_function[name];
    } else if (!actionPrefix(name).empty()) {
        std::string key = actionPrefix(name);
        return mCommand_to_function[key];
    } else {
        static ActionFunctionData dummy;
        return dummy;
    }
}

void MenuData::printActionHelp(std::ostream& out) const {
    out << "Options are:" << "\n";
    std::map<std::string, ActionFunctionData>::const_iterator m;
    for (m = mCommand_to_function.begin(); m != mCommand_to_function.end(); m++) {
        out << "  " << m->first << " - " << m->second.getDescription() << '\n';
    }
    out << '\n';

    //out << "Options are:" << "\n";
    //out << "  # - " << mCommand_to_function["#"].getDescription() << "\n";
    //out << "  comment - " << getAction("comment").getDescription() << "\n";
    //out << "  echo - " << getAction("echo").getDescription() << "\n";
    //out << "  help - " << getAction("help").getDescription() << "\n";
    //out << "  menu - " << getAction("menu").getDescription() << "\n";
    //out << "  quit - " << getAction("quit").getDescription() << "\n";
}
