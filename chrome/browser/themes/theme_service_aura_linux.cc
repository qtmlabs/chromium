// Copyright 2013 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/themes/theme_service_aura_linux.h"

#include "base/functional/bind.h"
#include "base/memory/raw_ptr.h"
#include "base/memory/scoped_refptr.h"
#include "base/values.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/themes/chrome_linux_ui_getter.h"
#include "chrome/browser/themes/custom_theme_supplier.h"
#include "chrome/browser/themes/theme_service.h"
#include "chrome/common/pref_names.h"
#include "components/prefs/pref_service.h"
#include "ui/color/system_theme.h"
#include "ui/gfx/image/image.h"
#include "ui/linux/linux_ui.h"
#include "ui/linux/linux_ui_factory.h"
#include "ui/native_theme/native_theme.h"
#include "ui/native_theme/native_theme_aura.h"
#include "ui/ozone/public/ozone_platform.h"

ThemeServiceAuraLinux::ThemeServiceAuraLinux(Profile* profile,
                                             const ThemeHelper& theme_helper)
    : ThemeService(profile, theme_helper) {}

ThemeServiceAuraLinux::~ThemeServiceAuraLinux() = default;

void ThemeServiceAuraLinux::Init() {
  ThemeService::Init();
  if (ui::OzonePlatform::IsInitialized() &&
      profile()->GetPrefs()->FindPreference(prefs::kUseCustomChromeFrame)) {
    UpdateCustomFramePrefDefault();
    custom_frame_pref_default_subscription_ =
        ui::OzonePlatform::GetInstance()
            ->RegisterCustomFramePrefDefaultChangedCallback(base::BindRepeating(
                &ThemeServiceAuraLinux::UpdateCustomFramePrefDefault,
                weak_ptr_factory_.GetWeakPtr()));
  }
}

void ThemeServiceAuraLinux::Shutdown() {
  custom_frame_pref_default_subscription_ = {};
  ThemeService::Shutdown();
}

void ThemeServiceAuraLinux::UpdateCustomFramePrefDefault() {
  profile()->GetPrefs()->SetDefaultPrefValue(
      prefs::kUseCustomChromeFrame,
      base::Value(ui::OzonePlatform::GetInstance()
                      ->GetPlatformProperties()
                      .custom_frame_pref_default));
}

// static
ui::SystemTheme ThemeServiceAuraLinux::GetSystemThemeForProfile(
    const Profile* profile) {
  return ui::SystemTheme::kDefault;
}

// static
ui::LinuxUiTheme* ThemeServiceAuraLinux::GetLinuxUiThemeForProfile(
    const Profile* profile) {
  return ChromeLinuxUiGetter::instance()
             ? ChromeLinuxUiGetter::instance()->GetForProfile(profile)
             : nullptr;
}
