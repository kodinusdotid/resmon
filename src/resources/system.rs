//! Uptime and static system information.

use serde::Serialize;

#[derive(Debug, Clone, PartialEq, Serialize)]
pub struct SystemInfo {
    pub hostname: String,
    pub os: String,
    pub kernel: String,
    pub cpu_model: String,
    pub cores: usize,
}

pub fn parse_uptime(src: &str) -> Option<f64> {
    src.split_whitespace().next()?.parse().ok()
}

pub fn parse_os_pretty_name(src: &str) -> Option<String> {
    src.lines()
        .find_map(|l| l.strip_prefix("PRETTY_NAME="))
        .map(|v| v.trim().trim_matches('"').to_string())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parsers() {
        assert_eq!(parse_uptime("12345.67 99999.00\n"), Some(12345.67));
        assert_eq!(parse_uptime(""), None);
        assert_eq!(
            parse_os_pretty_name("NAME=\"Ubuntu\"\nPRETTY_NAME=\"Ubuntu 26.10\"\n").as_deref(),
            Some("Ubuntu 26.10")
        );
        assert_eq!(parse_os_pretty_name("NAME=x"), None);
    }
}
