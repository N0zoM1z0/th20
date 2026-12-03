# MSVC thread, conversion and string archive leaves

Twenty original bodies match complete members of the pinned MSVC runtime archives. The thread detach and join routines bind directly to the original Win32 handle imports. The system-error message path binds its locale literal, trimming bitmap and message imports. The x86 integer/float conversions bind ISA dispatch and the original conversion constants. UCRT entries cover checked string concatenation, integer conversion, locale queries, and multibyte/wide-character conversion.

The attested listings and PE decode agree over 2,216 body bytes and one terminal alignment byte. All 72 COFF relocations bind to original imports, independently identified providers, or complete initialized data. See `.analysis/origin-boundary/archive-tail/` for the member and boundary records. The startup image-writability helper at `0x005428CF` remains pending because the listing does not cover all original instructions.
