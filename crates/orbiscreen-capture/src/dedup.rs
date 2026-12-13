use std::sync::Mutex;

use crate::CaptureError;

pub(crate) fn frame_is_unchanged(
    last_hash: &Mutex<Option<[u64; 2]>>,
    hash: [u64; 2],
) -> Result<bool, CaptureError> {
    let mut guard = last_hash
        .lock()
        .map_err(|_| CaptureError::Io("frame hash lock poisoned".into()))?;
    let unchanged = guard.as_ref() == Some(&hash);
    *guard = Some(hash);
    Ok(unchanged)
}

pub(crate) fn fast_frame_hash(data: &[u8]) -> [u64; 2] {
    let mut a: u64 = 0xcbf2_9ce4_8422_2325;
    let mut b: u64 = 0x9e37_79b9_7f4a_7c15;
    let mut rest = data;
    while rest.len() >= 16 {
        let mut lo = [0u8; 8];
        let mut hi = [0u8; 8];
        lo.copy_from_slice(&rest[..8]);
        hi.copy_from_slice(&rest[8..16]);
        a = (a ^ u64::from_le_bytes(lo)).wrapping_mul(0x0000_0100_0000_01b3);
        b = (b ^ u64::from_le_bytes(hi)).wrapping_mul(0x8da0_b8e1_8098_b5d5);
        rest = &rest[16..];
    }
    for &byte in rest {
        a = (a ^ u64::from(byte)).wrapping_mul(0x0000_0100_0000_01b3);
        b = (b ^ u64::from(byte)).wrapping_mul(0x0000_0100_0000_01b3);
    }
    a ^= data.len() as u64;
    b ^= data.len() as u64;
    [a, b]
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn hash_is_deterministic() {
        let data = b"orbiscreen frame";
        assert_eq!(fast_frame_hash(data), fast_frame_hash(data));
    }

    #[test]
    fn hash_detects_single_bit_change() {
        let a = vec![0u8; 4096];
        let mut b = a.clone();
        b[1234] ^= 1;
        assert_ne!(fast_frame_hash(&a), fast_frame_hash(&b));
    }

    #[test]
    fn hash_depends_on_length() {
        let short = vec![7u8; 100];
        let long = vec![7u8; 101];
        assert_ne!(fast_frame_hash(&short), fast_frame_hash(&long));
    }

    #[test]
    fn hash_handles_unaligned_tail() {
        let data = vec![3u8; 1001];
        assert_eq!(fast_frame_hash(&data), fast_frame_hash(&data));
    }

    #[test]
    fn hash_handles_empty_input() {
        assert_eq!(fast_frame_hash(&[]), fast_frame_hash(&[]));
    }
}
