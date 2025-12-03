// File: Command.hpp
// Author: Nee Zhong
// Date: 12/1/2025

#pragma once

#include <string>

/**
 * @brief Abstract base class for all commands in the Undo/Redo system.
 * This interface defines the methods that every command must implement.
 */
class Command {
public:
    /**
     * @brief Executes the command's primary action.
     * This method performs the main operation of the command.
     */
    virtual void execute() = 0;

    /**
     * @brief Undoes the action performed by execute().
     * This method reverses the changes made by execute().
     */
    virtual void undo() = 0;

    /**
     * @brief Re-applies the action performed by execute().
     * This method redoes the changes that were undone.
     */
    virtual void redo() = 0;

    /**
     * @brief Returns a stringified version of the command.
     * @return A const std::string describing the command.
     */
    virtual std::string toString() const = 0;

    /**
     * @brief Virtual destructor.
     */
    virtual ~Command() = default;
};