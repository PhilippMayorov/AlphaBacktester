#pragma once

#include <string>
#include <map>
#include <vector>
#include <memory>

namespace report {

/**
 * @brief Manages strategy parameter presets (Singleton Pattern)
 * 
 * Provides a single global instance for loading, saving, and managing
 * strategy parameter configurations. Ensures consistency across the application.
 * 
 * Design Pattern: Singleton (Creational)
 * - Ensures only one instance exists
 * - Provides global access point
 * - Lazy initialization
 */
class ParameterManager {
public:
    /**
     * @brief Get the singleton instance
     * @return Reference to the single ParameterManager instance
     */
    static ParameterManager& getInstance();

    // Delete copy constructor and assignment operator (Singleton pattern)
    ParameterManager(const ParameterManager&) = delete;
    ParameterManager& operator=(const ParameterManager&) = delete;

    /**
     * @brief Save strategy parameters to a preset
     * @param presetName Name of the preset
     * @param strategyName Name of the strategy
     * @param parameters Parameter key-value pairs
     * @return True if saved successfully
     */
    bool savePreset(const std::string& presetName,
                   const std::string& strategyName,
                   const std::vector<std::pair<std::string, double>>& parameters);

    /**
     * @brief Load strategy parameters from a preset
     * @param presetName Name of the preset
     * @param strategyName Name of the strategy
     * @return Parameter key-value pairs (empty if not found)
     */
    std::vector<std::pair<std::string, double>> loadPreset(
        const std::string& presetName,
        const std::string& strategyName) const;

    /**
     * @brief Get all preset names for a strategy
     * @param strategyName Name of the strategy
     * @return Vector of preset names
     */
    std::vector<std::string> getPresetNames(const std::string& strategyName) const;

    /**
     * @brief Delete a preset
     * @param presetName Name of the preset to delete
     * @param strategyName Name of the strategy
     * @return True if deleted successfully
     */
    bool deletePreset(const std::string& presetName, const std::string& strategyName);

    /**
     * @brief Check if a preset exists
     * @param presetName Name of the preset
     * @param strategyName Name of the strategy
     * @return True if preset exists
     */
    bool presetExists(const std::string& presetName, const std::string& strategyName) const;

    /**
     * @brief Clear all presets
     */
    void clearAllPresets();

    /**
     * @brief Load presets from file
     * @param filePath Path to the presets file
     * @return True if loaded successfully
     */
    bool loadFromFile(const std::string& filePath);

    /**
     * @brief Save presets to file
     * @param filePath Path to the presets file
     * @return True if saved successfully
     */
    bool saveToFile(const std::string& filePath) const;

private:
    /**
     * @brief Private constructor (Singleton pattern)
     */
    ParameterManager();

    /**
     * @brief Destructor
     */
    ~ParameterManager();

    /**
     * @brief Nested map structure: Strategy -> Preset Name -> Parameters
     */
    std::map<std::string, std::map<std::string, std::vector<std::pair<std::string, double>>>> m_presets;

    /**
     * @brief Create a unique key for storing presets
     */
    std::string createKey(const std::string& strategyName, const std::string& presetName) const;
};

} // namespace report
