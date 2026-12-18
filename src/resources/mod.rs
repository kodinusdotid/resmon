//! System resource readers. Parsers take `&str` so they are testable without /proc.

pub mod cpu;
pub mod disk;
pub mod memory;
pub mod system;
