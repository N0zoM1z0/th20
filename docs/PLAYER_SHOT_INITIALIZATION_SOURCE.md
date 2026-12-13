# PlayerShot initializer and callback table source

The maintained PlayerShot::initialize now implements the entire native
shot setup at 0x00504E90: record and option selection, damage and extent,
callback selection, motion origin and angle, beam group registration,
animation orientation and scale, damage-region creation, initialization
callback, sound request and final position publication.

The current ordinary MSVC C++20 contribution is 2,972 bytes, including
the 2,949-byte body and its five-destination orientation switch table.
All 2,468 non-relocation bytes agree. A diagnostic replay of all 126
relocation fields also agrees using the two previously hypothesized
zero-object addresses. This is not a canonical exact unit.

PlayerShotCallbacks.cpp supplies the 32 initializer, 17 update and 11
hit entries with their actual typed member pointers. The generated
128-, 68- and 44-byte prefixes, independently bound through 57 callback
relocations (including repeated entries and the folded no-op), each
occur uniquely in native read-only data at 0x00573178, 0x00573200 and
0x00573248 respectively. Their HIGHLOW sites match. These are the
reviewed prefixes, not claims about the original trailing array bounds.

The supplied SHT resources use only auxiliary selector zero. The
maintained auxiliary array supplies that entry, without claiming an
unobserved extent. The shared shot origin is a constant-initialized
Vector3::zero() in read-only storage, also used by the existing beam
callback. The exact native identities of those two zero-only objects
remain unresolved by independent evidence; see
PLAYER_SHOT_INITIALIZATION_FRONTIER.md. The initializer therefore
receives source-present credit only.

The diagnostic binder and independent prefix comparison are retained
in .analysis/gptweb-shot-initialize/. The new objects have no generated
assembly, artificial padding or machine-code byte arrays.
