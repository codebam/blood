use super::*;

#[test]
fn empty_and_end_views() {
    assert_eq!(get_view(&Text::new(), 0, 0), Some(""));
    assert_eq!(text_slice("ü", 2, 2), "");
    let mut bytes = Bytes::new();
    assert!(slice_mut(&mut bytes, 0, 0).is_empty());
    bytes.push(255);
    assert!(view_range(&bytes, 1, 1).is_empty());
}

#[test]
fn offsets_count_bytes_not_scalars() {
    let text = Text::from("aü🦀");
    assert_eq!(text.len(), 7);
    assert_eq!(get_view(&text, 1, 3), Some("ü"));
    assert_eq!(text_slice(&text, 3, 7), "🦀");
    assert_eq!(view_range(text.as_bytes(), 2, 3), &[0xbc]);
    for (lo, hi) in [(0, 2), (2, 3), (4, 4), (3, 1), (0, 8), (0, u64::MAX)] {
        assert_eq!(get_view(&text, lo, hi), None);
    }
}

#[test]
fn move_text_into_bytes_and_mutate_independent_clones() {
    let mut text = Text::from("abc");
    let copy = text.clone();
    text.push('!');
    let mut bytes: Bytes = text.into_bytes();
    let snapshot = bytes.clone();
    slice_mut(&mut bytes, 1, 3).copy_from_slice(&[0, 255]);
    assert_eq!(view_range(&bytes, 0, 4), &[b'a', 0, 255, b'!']);
    assert_eq!(snapshot, b"abc!");
    assert_eq!(copy, "abc");
}

#[test]
#[should_panic(expected = "utf8_boundary")]
fn empty_mid_scalar_is_not_a_text_view() {
    text_slice("ü", 1, 1);
}

#[test]
#[should_panic(expected = "bounds_check")]
fn bounds_precede_utf8_checks() {
    text_slice("ü", 1, 3);
}

#[test]
#[should_panic(expected = "bounds_check")]
fn reversed_byte_range() {
    view_range(b"ab", 2, 1);
}

#[test]
#[should_panic(expected = "bounds_check")]
fn spare_capacity_is_not_initialized() {
    slice_mut(&mut Bytes::with_capacity(8), 0, 1);
}

#[test]
#[should_panic(expected = "bounds_check")]
fn oversized_byte_offset() {
    view_range(b"a", 0, u64::MAX);
}
