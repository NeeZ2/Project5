// File: FitlerCommand.hpp
// Author: Nee Zhong
// Date: 12/1/2025

#pragma once

#include "Command.hpp"
#include "files/image/ImageFile.hpp"
#include "filters/ImageFilter.hpp"
#include <memory>
#include <vector>

/**
 * @brief Command for applying an image filter, supporting undo and redo.
 */
class FilterCommand : public Command {
private:
    ImageFile& image_;  // Reference to the image being modified
    const std::shared_ptr<ImageFilter> applied_filter_;  // The filter to apply
    std::vector<std::vector<Pixel>> before_pixels_;  // State before filter application
    std::vector<std::vector<Pixel>> after_pixels_;   // State after filter application

public:
    /**
     * @brief Constructor for FilterCommand.
     * @param image The ImageFile to modify.
     * @param filter The filter to apply.
     */
    FilterCommand(ImageFile& image, const ImageFilter& filter);

    /**
     * @brief Executes the filter application.
     * @post
     * 1. The pixel data of the image's state *before* filtering is stored.
     * 2. The filter is applied to the image passed in the constructor (and modifying that original image object directly)
     * 3. The pixel data of the image's *after* filtering is stored.
     */
    void execute() override;

    /**
     * @brief Undoes the filter application.
     * @post The modified Image's pixels are restored to the pixel data before the filter was applied.
     */
    void undo() override;

    /**
     * @brief Re-applies the filter application.
     * @post The modified Image's pixels are restored the pixel data after the filter was applied.
     */
    void redo() override;

    /**
     * @brief Generates a string representation of the command.
     * @return A string in the format: "<Filter Name> --> <Filename>"
     */
    std::string toString() const override;

    /**
     * @brief Gets the image file modified by this command.
     * @return The ImageFile object.
     */
    ImageFile& getModifiedImage() const;

    /**
     * @brief Gets the filter that was applied by this command.
     * @return A shared_ptr to the ImageFilter.
     */
    std::shared_ptr<ImageFilter> getAppliedFilter() const;
};