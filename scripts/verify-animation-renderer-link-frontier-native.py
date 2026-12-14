#!/usr/bin/env python3
"""Renderer update's real 40/42B list helpers versus compiled 40/42B probe.

Verify the original 63/61B link callees and the now-exact 40/42B list bodies.
The canonical units independently bind the complete relocation roles.
"""
import argparse
import hashlib
import importlib.util
import struct
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
ps = importlib.util.spec_from_file_location('renderer_frontier_pe', ROOT / 'scripts/verify-animation-draw-boss-native.py')
pe = importlib.util.module_from_spec(ps)
ps.loader.exec_module(pe)
cs = importlib.util.spec_from_file_location('renderer_frontier_coff', ROOT / 'scripts/compare-coff-function.py')
coff = importlib.util.module_from_spec(cs)
cs.loader.exec_module(coff)

SPECS = (
 # Key, address, length, original SHA-256, C++20 Animation template symbol.
 ('link_ctor', 0x00418A10, 63,
  '27c57c87da6dfeefa66873ffcc00657563332c95b0005a59a2480f6e526c94bd',
  '??0?$IntrusiveLink@VAnimation@th20@@@th20@@QAE@XZ'),
 ('link_initialize', 0x0044A670, 61,
  '9eb41128746354b9f5236dedc33bb847d4f905f5893fd63798ab5e040c717062',
  '?initialize@?$IntrusiveLink@VAnimation@th20@@@th20@@QAEXPAVAnimation@2@@Z'),
 ('list_ctor', 0x00418A50, 40,
  '2ff50d0ce1b86ffa1cf0150cfe4b8edbc22c858913354421c9ac2442c048f830',
  '??0?$IntrusiveList@VAnimation@th20@@@th20@@QAE@XZ'),
 ('list_reset', 0x0044A640, 42,
  'e170d8384142cf82e1f48671d10eeb30bf5f44155cb7649ffda5aaa0b4602f00',
  '?reset@?$IntrusiveList@VAnimation@th20@@@th20@@QAEXPAVAnimation@2@@Z'),
)

def verify(candidate):
    image,_ = pe.verified_target()
    base,sections=pe.parse_sections(image)
    highlow=pe.physical_highlow(image,base,sections)
    for name,addr,length,sha,symbol in SPECS:
        body=pe.raw_at(image,base,sections,addr,length)
        assert hashlib.sha256(body).hexdigest()==sha,(name,'target SHA')
        instructions=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(body,addr))
        assert instructions[-1].address+instructions[-1].size==addr+length
        assert instructions[-1].mnemonic=='ret'
        assert not any(addr<=p<addr+length for p in highlow)
        calls={i.address-addr:(i.address+5+struct.unpack_from('<i',i.bytes,1)[0])&0xffffffff
               for i in instructions if i.size==5 and i.bytes[0]==0xe8}
        expected={'link_ctor':{},'link_initialize':{},'list_ctor':{0x0A:0x00418A10},
                  'list_reset':{0x16:0x0044A670}}[name]
        assert calls==expected,(name,calls,expected)
        print(f'PASS original {name}: {length}B/{len(instructions)} x86, real call sites and SHA')
        if not candidate:continue
        code, rels = coff.object_function(candidate, symbol, length)
        assert len(code) == length
        expected_symbols = {
            'list_ctor': '??0?$IntrusiveLink@VAnimation@th20@@@th20@@QAE@XZ',
            'list_reset': '?initialize@?$IntrusiveLink@VAnimation@th20@@@th20@@QAEXPAVAnimation@2@@Z',
        }
        if name in expected_symbols:
            offset, target = next(iter(expected.items()))
            assert len(rels) == 1
            relocation = rels[0]
            assert relocation['offset'] == offset + 1
            assert relocation['type'] == 'REL32'
            assert relocation['symbol'] == expected_symbols[name]
            assert relocation['addend'] == 0
            assert code[:offset+1] == body[:offset+1]
            assert code[offset+5:] == body[offset+5:]
        else:
            assert not rels and code == body
        print(f'PASS {name}: complete {length}/{length} bytes with native call roles')
    print('Animation list constructor and reset are now covered by canonical exact units.')

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--candidate-object',type=Path)
    args=parser.parse_args()
    verify(args.candidate_object)
