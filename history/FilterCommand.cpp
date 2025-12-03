// File: FitlerCommand.cpp
// Author: Nee Zhong
// Date: 12/1/2025

#include "FilterCommand.hpp"
#include "files/image/ImageFile.hpp"
#include "filters/ImageFilter.hpp"
#include <memory>

/**
 * @brief Constructor for FilterCommand.
 * Initializes the image reference and clones the filter.
 * @param image The ImageFile to modify.
 * @param filter The filter to apply.
 */
FilterCommand::FilterCommand(ImageFile& image, const ImageFilter& filter)
    : image_(image), applied_filter_(filter.clone()) {
    // Constructor body is empty as initialization is done in initializer list
}

/**
 * @brief Executes the filter application.
 * Saves the before state, applies the filter, and saves the after state.
 */
void FilterCommand::execute() {
    // Save the state before applying the filter
    before_pixels_ = image_.getPixels();

    // Apply the filter to the image
    applied_filter_->apply(image_);

    // Save the state after applying the filter
    after_pixels_ = image_.getPixels();
}

/**
 * @brief Undoes the filter application.
 * Restores the image to the state before the filter was applied.
 */
void FilterCommand::undo() {
    // Restore the pixels to the before state
    image_.setPixels(before_pixels_);
}

/**
 * @brief Re-applies the filter application.
 * Restores the image to the state after the filter was applied.
 */
void FilterCommand::redo() {
    // Restore the pixels to the after state
    image_.setPixels(after_pixels_);
}

/**
 * @brief Returns a string representation of the command.
 * @return A string in the format: "<Filter Name> --> <Filename>"
 */
std::string FilterCommand::toString() const {
    return applied_filter_->name() + " --> " + image_.getFilename();
}

/**
 * @brief Gets the image file modified by this command.
 * @return The ImageFile object.
 */
ImageFile& FilterCommand::getModifiedImage() const {
    return image_;
}

/**
 * @brief Gets the filter that was applied by this command.
 * @return A shared_ptr to the ImageFilter.
 */
std::shared_ptr<ImageFilter> FilterCommand::getAppliedFilter() const {
    return applied_filter_;
}