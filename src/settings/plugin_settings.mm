#include "settings/plugin_settings.h"

#import <Foundation/Foundation.h>

#include "utils/log.h"

namespace unideskinput {

namespace {

NSString* const kSettingsDirectory = @"UnideskInput";
NSString* const kSettingsFileName = @"UserSettings.plist";

NSString* const kKeyboardSourceKey = @"keyboard_source";
NSString* const kMouseSourceKey = @"mouse_source";
NSString* const kMouseScrollSourceKey = @"mouse_scroll_source";
NSString* const kCameraHorizontalSensitivityKey = @"camera_horizontal_sensitivity";
NSString* const kCameraVerticalSensitivityKey = @"camera_vertical_sensitivity";
NSString* const kCameraVerticalInvertedKey = @"camera_vertical_inverted";
NSString* const kScrollSensitivityMouseVisibleKey = @"scroll_sensitivity_mouse_visible";
NSString* const kScrollSensitivityMouseHiddenKey = @"scroll_sensitivity_mouse_hidden";
NSString* const kSocketInputEnabledKey = @"socket_input_enabled";
NSString* const kSocketPortKey = @"socket_port";
NSString* const kSocketPathKey = @"socket_path";

float ClampSensitivity(float value) {
  if (value < PluginSettingsStore::kMinSensitivity) {
    return PluginSettingsStore::kMinSensitivity;
  }
  if (value > PluginSettingsStore::kMaxSensitivity) {
    return PluginSettingsStore::kMaxSensitivity;
  }
  return value;
}

NSString* SettingsPath() {
  NSArray<NSString*>* paths = NSSearchPathForDirectoriesInDomains(
      NSApplicationSupportDirectory, NSUserDomainMask, YES);
  NSString* directory = paths.firstObject;
  if (directory == nil) {
    directory = NSHomeDirectory();
  }
  NSString* settings_directory = [directory stringByAppendingPathComponent:kSettingsDirectory];
  return [settings_directory stringByAppendingPathComponent:kSettingsFileName];
}

float ReadSensitivity(NSDictionary* dictionary, NSString* key, float fallback) {
  id value = dictionary[key];
  if (![value isKindOfClass:[NSNumber class]]) {
    return fallback;
  }
  return ClampSensitivity([(NSNumber*)value floatValue]);
}

int ClampInt(int value, int min_value, int max_value) {
  if (value < min_value) {
    return min_value;
  }
  if (value > max_value) {
    return max_value;
  }
  return value;
}

int ReadInteger(NSDictionary* dictionary, NSString* key, int fallback) {
  id value = dictionary[key];
  if (![value isKindOfClass:[NSNumber class]]) {
    return fallback;
  }
  return [(NSNumber*)value intValue];
}

}  // namespace

PluginSettingsStore& PluginSettingsStore::GetInstance() {
  static PluginSettingsStore instance;
  return instance;
}

void PluginSettingsStore::Load(const PluginSettings& defaults) {
  defaults_ = defaults;
  settings_ = defaults_;

  NSString* path = SettingsPath();
  NSDictionary* dictionary = [NSDictionary dictionaryWithContentsOfFile:path];
  if (dictionary == nil) {
    LogInfo("Plugin settings not found, using defaults");
    return;
  }

  settings_.keyboard_source = static_cast<KeyboardSource>(ClampInt(
      ReadInteger(dictionary, kKeyboardSourceKey,
          static_cast<int>(settings_.keyboard_source)),
      0, 1));
  settings_.mouse_source = static_cast<MouseSource>(ClampInt(
      ReadInteger(dictionary, kMouseSourceKey,
          static_cast<int>(settings_.mouse_source)),
      0, 1));
  settings_.mouse_scroll_source = static_cast<MouseScrollSource>(ClampInt(
      ReadInteger(dictionary, kMouseScrollSourceKey,
          static_cast<int>(settings_.mouse_scroll_source)),
      0, 2));

  settings_.camera_horizontal_sensitivity = ReadSensitivity(dictionary,
      kCameraHorizontalSensitivityKey, settings_.camera_horizontal_sensitivity);
  settings_.camera_vertical_sensitivity = ReadSensitivity(dictionary,
      kCameraVerticalSensitivityKey, settings_.camera_vertical_sensitivity);
  settings_.scroll_sensitivity_mouse_visible = ReadSensitivity(dictionary,
      kScrollSensitivityMouseVisibleKey, settings_.scroll_sensitivity_mouse_visible);
  settings_.scroll_sensitivity_mouse_hidden = ReadSensitivity(dictionary,
      kScrollSensitivityMouseHiddenKey, settings_.scroll_sensitivity_mouse_hidden);

  id inverted = dictionary[kCameraVerticalInvertedKey];
  if ([inverted isKindOfClass:[NSNumber class]]) {
    settings_.camera_vertical_inverted = [(NSNumber*)inverted boolValue];
  }

  id socket_enabled = dictionary[kSocketInputEnabledKey];
  if ([socket_enabled isKindOfClass:[NSNumber class]]) {
    settings_.socket_input_enabled = [(NSNumber*)socket_enabled boolValue];
  }

  settings_.socket_port = ClampInt(
      ReadInteger(dictionary, kSocketPortKey, settings_.socket_port),
      PluginSettingsStore::kMinSocketPort,
      PluginSettingsStore::kMaxSocketPort);

  id socket_path = dictionary[kSocketPathKey];
  if ([socket_path isKindOfClass:[NSString class]]) {
    settings_.socket_path = [(NSString*)socket_path UTF8String];
  }
}

void PluginSettingsStore::Save() {
  NSString* socket_path = [NSString stringWithUTF8String:settings_.socket_path.c_str()];
  NSDictionary* dictionary = @{
    kKeyboardSourceKey : @(static_cast<int>(settings_.keyboard_source)),
    kMouseSourceKey : @(static_cast<int>(settings_.mouse_source)),
    kMouseScrollSourceKey : @(static_cast<int>(settings_.mouse_scroll_source)),
    kCameraHorizontalSensitivityKey : @(settings_.camera_horizontal_sensitivity),
    kCameraVerticalSensitivityKey : @(settings_.camera_vertical_sensitivity),
    kCameraVerticalInvertedKey : @(settings_.camera_vertical_inverted),
    kScrollSensitivityMouseVisibleKey : @(settings_.scroll_sensitivity_mouse_visible),
    kScrollSensitivityMouseHiddenKey : @(settings_.scroll_sensitivity_mouse_hidden),
    kSocketInputEnabledKey : @(settings_.socket_input_enabled),
    kSocketPortKey : @(settings_.socket_port),
    kSocketPathKey : socket_path != nil ? socket_path : @"",
  };

  NSString* path = SettingsPath();
  NSString* directory = path.stringByDeletingLastPathComponent;

  NSFileManager* file_manager = [NSFileManager defaultManager];
  if (![file_manager fileExistsAtPath:directory]) {
    NSError* error = nil;
    if (![file_manager createDirectoryAtPath:directory
                 withIntermediateDirectories:YES
                                  attributes:nil
                                       error:&error]) {
      LogError("Failed to create the plugin settings folder");
      LogError(directory.UTF8String);
      return;
    }
  }

  if (![dictionary writeToFile:path atomically:YES]) {
    LogError("Failed to save plugin settings");
    LogError(path.UTF8String);
  }
}

void PluginSettingsStore::ResetToDefaults() {
  settings_ = defaults_;
}

void PluginSettingsStore::SetKeyboardSource(KeyboardSource source) {
  settings_.keyboard_source = source;
}

void PluginSettingsStore::SetMouseSource(MouseSource source) {
  settings_.mouse_source = source;
}

void PluginSettingsStore::SetMouseScrollSource(MouseScrollSource source) {
  settings_.mouse_scroll_source = source;
}

void PluginSettingsStore::SetCameraHorizontalSensitivity(float value) {
  settings_.camera_horizontal_sensitivity = ClampSensitivity(value);
}

void PluginSettingsStore::SetCameraVerticalSensitivity(float value) {
  settings_.camera_vertical_sensitivity = ClampSensitivity(value);
}

void PluginSettingsStore::SetCameraVerticalInverted(bool value) {
  settings_.camera_vertical_inverted = value;
}

void PluginSettingsStore::SetScrollSensitivityMouseVisible(float value) {
  settings_.scroll_sensitivity_mouse_visible = ClampSensitivity(value);
}

void PluginSettingsStore::SetScrollSensitivityMouseHidden(float value) {
  settings_.scroll_sensitivity_mouse_hidden = ClampSensitivity(value);
}

void PluginSettingsStore::SetSocketInputEnabled(bool value) {
  settings_.socket_input_enabled = value;
}

void PluginSettingsStore::SetSocketPort(int port) {
  settings_.socket_port = ClampInt(
      port,
      PluginSettingsStore::kMinSocketPort,
      PluginSettingsStore::kMaxSocketPort);
}

void PluginSettingsStore::SetSocketPath(const std::string& path) {
  settings_.socket_path = path;
}

}  // namespace unideskinput
