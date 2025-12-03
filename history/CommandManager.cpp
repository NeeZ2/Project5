// File: CommandManager.cpp
// Author: Nee Zhong
// Date: 12/1/2025

#include "CommandManager.hpp"

/**
 * @brief Executes a new command.
 * @param command A const reference to a shared_ptr<Command> to be executed.
 * @post
 * 1. The command's execute() method is called.
 * 2. The command is pushed onto the undo stack.
 * 3. The redo stack is cleared.
 */
void CommandManager::doCommand(const std::shared_ptr<Command>& command) {
    command->execute();
    undo_stack_.push(command);
    // Clear the redo stack when a new command is executed
    while (!redo_stack_.empty()) {
        redo_stack_.pop();
    }
}

/**
 * @brief Undoes the most recent command.
 * @post
 * 1. If the undo stack is not empty:
 * 2. The top command is popped from the undo stack.
 * 3. The command's undo() method is called.
 * 4. The command is pushed onto the redo stack.
 */
void CommandManager::undo() {
    if (!undo_stack_.empty()) {
        std::shared_ptr<Command> command = undo_stack_.top();
        undo_stack_.pop();
        command->undo();
        redo_stack_.push(command);
    }
}

/**
 * @brief Redoes the most recently undone command.
 * @post
 * 1. If the redo stack is not empty:
 * 2. The top command is popped from the redo stack.
 * 3. The command's redo() method is called.
 * 4. The command is pushed onto the undo stack.
 */
void CommandManager::redo() {
    if (!redo_stack_.empty()) {
        std::shared_ptr<Command> command = redo_stack_.top();
        redo_stack_.pop();
        command->redo();
        undo_stack_.push(command);
    }
}

/**
 * @brief Checks if an undo operation is possible.
 * @return True if there are moves to be undone, false otherwise.
 */
bool CommandManager::canUndo() const {
    return !undo_stack_.empty();
}

/**
 * @brief Checks if a redo operation is possible.
 * @return True if there are moves to be redone, false otherwise.
 */
bool CommandManager::canRedo() const {
    return !redo_stack_.empty();
}