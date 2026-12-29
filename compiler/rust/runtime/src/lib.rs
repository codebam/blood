#![forbid(unsafe_code)]
//! Blood owners are Rust String and Vec<u8>. Use ordinary moves and explicit
//! .clone() on owners, or .to_owned() to copy a view. Slices borrow their
//! source and take half-open byte offsets, not character indices.

use std::ops::Range;

pub type Text = String;
pub type Bytes = Vec<u8>;

fn offsets(from: u64, to: u64) -> Option<Range<usize>> {
    Some(usize::try_from(from).ok()?..usize::try_from(to).ok()?)
}

/// Blood std.text.get_view: reject invalid bounds and split UTF-8 scalars.
pub fn get_view(text: &str, from: u64, to: u64) -> Option<&str> {
    text.get(offsets(from, to)?)
}

/// Blood text indexing checks bounds before checking UTF-8 boundaries.
pub fn text_slice(text: &str, from: u64, to: u64) -> &str {
    assert!(from <= to && to <= text.len() as u64, "bounds_check");
    get_view(text, from, to).expect("utf8_boundary")
}

/// Blood std.bytes.Bytes.view_range. Only initialized bytes are accessible.
pub fn view_range(bytes: &[u8], from: u64, to: u64) -> &[u8] {
    offsets(from, to)
        .and_then(|range| bytes.get(range))
        .expect("bounds_check")
}

/// Blood std.bytes.Bytes.slice_mut. Mutations write through to the owner.
pub fn slice_mut(bytes: &mut [u8], from: u64, to: u64) -> &mut [u8] {
    offsets(from, to)
        .and_then(|range| bytes.get_mut(range))
        .expect("bounds_check")
}

#[cfg(test)]
mod mvp;
