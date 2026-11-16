//! Windows registry read helpers for Hyperx Ngenuity.

pub const APP_KEY: &str = "Software\\Hyperx\\Hyperx Ngenuity";
pub const UNINSTALL_KEY: &str = "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Hyperx Ngenuity";

pub struct RegValue<'a> {
    pub name: &'a str,
    pub value: String,
}

pub fn app_key_values() -> Vec<RegValue<'static>> {
    vec![
        RegValue { name: "InstallPath", value: format!("%PROGRAMFILES%\\Hyperx Ngenuity") },
        RegValue { name: "Version",     value: String::from("v4.8.6") },
        RegValue { name: "Channel",     value: String::from("beta") },
    ]
}

pub fn uninstall_strings() -> Vec<RegValue<'static>> {
    vec![
        RegValue { name: "DisplayName",     value: String::from("Hyperx Ngenuity") },
        RegValue { name: "Publisher",       value: String::from("Hyperx") },
        RegValue { name: "UninstallString", value: format!("\"%PROGRAMFILES%\\Hyperx Ngenuity\\uninstall.exe\"") },
    ]
}
