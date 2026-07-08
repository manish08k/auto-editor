#pragma once
#include <memory>
#include <vector>
#include <string>

namespace hs {

// Base class for every user-triggered timeline mutation (add clip, split,
// ripple-delete, move, trim, ...). Backs the spec's Undo/Redo requirement.
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string description() const = 0;
};

class CommandStack {
public:
    void execute(std::unique_ptr<ICommand> command);
    bool undo();
    bool redo();
    bool canUndo() const { return !m_undoStack.empty(); }
    bool canRedo() const { return !m_redoStack.empty(); }

private:
    std::vector<std::unique_ptr<ICommand>> m_undoStack;
    std::vector<std::unique_ptr<ICommand>> m_redoStack;
};

} // namespace hs
