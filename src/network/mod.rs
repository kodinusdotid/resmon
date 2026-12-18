//! Network monitoring: interface discovery, counter-delta rate calculation, formatting.

pub mod format;
pub mod iface;
pub mod rate;

pub use iface::InterfaceInfo;
pub use rate::RateCalc;
