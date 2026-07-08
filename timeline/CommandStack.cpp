#include "CommandStack.h"

namespace hs {

void CommandStack::execute(std::unique_ptr<ICommand> command) {
    command->execute();
    m_undoStack.push_back(std::move(command));
    m_redoStack.clear();
}

bool CommandStack::undo() {
    if (m_undoStack.empty()) return false;
    auto command = std::move(m_undoStack.back());
    m_undoStack.pop_back();
    command->undo();
    m_redoStack.push_back(std::move(command));
    return true;
}

bool CommandStack::redo() {
    if (m_redoStack.empty()) return false;
    auto command = std::move(m_redoStack.back());
    m_redoStack.pop_back();
    command->execute();
    m_undoStack.push_back(std::move(command));
    return true;
}

} // namespace hs
