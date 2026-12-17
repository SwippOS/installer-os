#![no_std]
//! Policy mirror of the C install-plan validation.
pub const MIN_DISK_BYTES: u64 = 512 * 1024 * 1024;
#[derive(Debug, PartialEq, Eq)]
pub enum PlanError { TooSmall, MissingChecksum, UnconfirmedTarget }
pub fn validate(disk_bytes: u64, checksum: u32, dry_run: bool, confirmed: bool) -> Result<(), PlanError> {
    if disk_bytes < MIN_DISK_BYTES { return Err(PlanError::TooSmall); }
    if checksum == 0 { return Err(PlanError::MissingChecksum); }
    if !dry_run && !confirmed { return Err(PlanError::UnconfirmedTarget); }
    Ok(())
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test] fn dry_run_needs_no_confirmation() { assert_eq!(validate(1<<32, 7, true, false), Ok(())); }
    #[test] fn real_write_needs_confirmation() { assert_eq!(validate(1<<32, 7, false, false), Err(PlanError::UnconfirmedTarget)); }
    #[test] fn small_disk_rejected() { assert_eq!(validate(1024, 7, true, false), Err(PlanError::TooSmall)); }
}
