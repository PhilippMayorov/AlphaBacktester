#include "ParameterManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>

namespace report {

// Singleton implementation
ParameterManager& ParameterManager::getInstance()
{
    // Meyer's Singleton - thread-safe in C++11 and later
    static ParameterManager instance;
    return instance;
}

// Private constructor
ParameterManager::ParameterManager()
{
    // Initialize with some default presets
    // Moving Average default presets
    savePreset("Conservative", "Moving Average", {{"shortWindow", 20}, {"longWindow", 100}});
    savePreset("Aggressive", "Moving Average", {{"shortWindow", 5}, {"longWindow", 20}});
    savePreset("Standard", "Moving Average", {{"shortWindow", 10}, {"longWindow", 50}});

    // Mean Reversion default presets
    savePreset("Standard", "Mean Reversion", {{"lookbackPeriod", 20}, {"deviationThreshold", 2.0}});
    savePreset("Sensitive", "Mean Reversion", {{"lookbackPeriod", 10}, {"deviationThreshold", 1.5}});
    savePreset("Conservative", "Mean Reversion", {{"lookbackPeriod", 30}, {"deviationThreshold", 2.5}});

    // Momentum default presets
    savePreset("Standard", "Momentum", {{"momentumPeriod", 14}, {"threshold", 0.0}});
    savePreset("Fast", "Momentum", {{"momentumPeriod", 7}, {"threshold", 0.0}});
    savePreset("Slow", "Momentum", {{"momentumPeriod", 21}, {"threshold", 0.0}});
}

ParameterManager::~ParameterManager() = default;

bool ParameterManager::savePreset(const std::string& presetName,
                                  const std::string& strategyName,
                                  const std::vector<std::pair<std::string, double>>& parameters)
{
    if (presetName.empty() || strategyName.empty() || parameters.empty()) {
        return false;
    }

    m_presets[strategyName][presetName] = parameters;
    return true;
}

std::vector<std::pair<std::string, double>> ParameterManager::loadPreset(
    const std::string& presetName,
    const std::string& strategyName) const
{
    auto strategyIt = m_presets.find(strategyName);
    if (strategyIt == m_presets.end()) {
        return {};  // Strategy not found
    }

    auto presetIt = strategyIt->second.find(presetName);
    if (presetIt == strategyIt->second.end()) {
        return {};  // Preset not found
    }

    return presetIt->second;
}

std::vector<std::string> ParameterManager::getPresetNames(const std::string& strategyName) const
{
    std::vector<std::string> names;

    auto strategyIt = m_presets.find(strategyName);
    if (strategyIt == m_presets.end()) {
        return names;  // No presets for this strategy
    }

    for (const auto& [presetName, params] : strategyIt->second) {
        names.push_back(presetName);
    }

    return names;
}

bool ParameterManager::deletePreset(const std::string& presetName, const std::string& strategyName)
{
    auto strategyIt = m_presets.find(strategyName);
    if (strategyIt == m_presets.end()) {
        return false;
    }

    auto presetIt = strategyIt->second.find(presetName);
    if (presetIt == strategyIt->second.end()) {
        return false;
    }

    strategyIt->second.erase(presetIt);
    return true;
}

bool ParameterManager::presetExists(const std::string& presetName, const std::string& strategyName) const
{
    auto strategyIt = m_presets.find(strategyName);
    if (strategyIt == m_presets.end()) {
        return false;
    }

    return strategyIt->second.find(presetName) != strategyIt->second.end();
}

void ParameterManager::clearAllPresets()
{
    m_presets.clear();
}

bool ParameterManager::loadFromFile(const std::string& filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    clearAllPresets();

    std::string line;
    std::string currentStrategy;
    std::string currentPreset;

    while (std::getline(file, line)) {
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // Check for section headers [Strategy:Preset]
        if (line[0] == '[' && line.back() == ']') {
            std::string section = line.substr(1, line.length() - 2);
            size_t colonPos = section.find(':');
            if (colonPos != std::string::npos) {
                currentStrategy = section.substr(0, colonPos);
                currentPreset = section.substr(colonPos + 1);
            }
            continue;
        }

        // Parse parameter lines (name=value)
        size_t equalPos = line.find('=');
        if (equalPos != std::string::npos && !currentStrategy.empty() && !currentPreset.empty()) {
            std::string paramName = line.substr(0, equalPos);
            std::string paramValue = line.substr(equalPos + 1);

            // Trim whitespace
            paramName.erase(0, paramName.find_first_not_of(" \t"));
            paramName.erase(paramName.find_last_not_of(" \t") + 1);
            paramValue.erase(0, paramValue.find_first_not_of(" \t"));
            paramValue.erase(paramValue.find_last_not_of(" \t") + 1);

            try {
                double value = std::stod(paramValue);
                m_presets[currentStrategy][currentPreset].push_back({paramName, value});
            } catch (...) {
                // Skip invalid values
                continue;
            }
        }
    }

    file.close();
    return true;
}

bool ParameterManager::saveToFile(const std::string& filePath) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    file << "# Strategy Parameter Presets\n";
    file << "# Format: [StrategyName:PresetName]\n";
    file << "#         parameterName=value\n\n";

    for (const auto& [strategyName, presets] : m_presets) {
        for (const auto& [presetName, params] : presets) {
            file << "[" << strategyName << ":" << presetName << "]\n";
            for (const auto& [paramName, paramValue] : params) {
                file << paramName << "=" << paramValue << "\n";
            }
            file << "\n";
        }
    }

    file.close();
    return true;
}

std::string ParameterManager::createKey(const std::string& strategyName, 
                                       const std::string& presetName) const
{
    return strategyName + "::" + presetName;
}

} // namespace report
