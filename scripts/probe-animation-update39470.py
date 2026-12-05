#!/usr/bin/env python3
"""Compile and measure the complete, intentionally nonexact Animation VM source."""
from __future__ import annotations
import collections
import hashlib
import importlib.util
import re
import struct
import subprocess
import sys
import tomllib
from pathlib import Path
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'scripts'))
def load(name,path):
 spec=importlib.util.spec_from_file_location(name,ROOT/path);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m);return m
pe=load('animation_update_pe','scripts/verify-animation-draw-boss-native.py')
cf=load('animation_update_coff','scripts/compare-coff-function.py')
ADDRESS=0x0042B5D0
ORIGINAL_SIZE=39470
ORIGINAL_SHA='044f8246c167aaaf50c00a46a86baa1898e70af55ca5715bcc2450289ba83b87'
ORIGINAL_INSTRUCTIONS=8559
ORIGINAL_CALLS=505
ORIGINAL_HIGHLOW=55
DISPATCH_TABLE_ADDRESS=0x00435284
DISPATCH_TABLE_SIZE=0x27c
DISPATCH_TABLE_SHA256='a030f37522ea5b860c9a06ab56c02978832b477fd4e7c6f94957fbadc7cab34d'
SYMBOL='?update@Animation@th20@@QAEHXZ'
ORIGINAL_CALL_TARGET_SEQUENCE=[]
CANDIDATE_SIZE=40772
CANDIDATE_CODE_SIZE=39492
CANDIDATE_INSTRUCTIONS=8563
CANDIDATE_STACK_FRAME=0x804
CANDIDATE_DIR32=216
CANDIDATE_LOCAL_LABEL_DIR32=163
CANDIDATE_EXTERNAL_DIR32=53
CANDIDATE_JUMP_TABLE_ENTRIES=161
CANDIDATE_CALLS=505
CANDIDATE_CALL_SEQUENCE_MATCHES=505
CANDIDATE_PHYSICAL_CALL_SITE_MATCHES=42
CANDIDATE_CALL_OFFSET_DELTA=6127
SECURITY_COOKIE=0x005429EE
SPECIAL_CALL_TARGETS={
 '?project_corners@Animation@th20@@QAEXPAUVector3@2@@Z':0x00445770,
 '?interpolate_primary_rgb_438d50@NativeAnimationColorConfigView@th20@@QAEXHHABUColor3@2@0@Z':0x00438D50,
 '?interpolate_rgb_438cc0@NativeAnimationColorConfigView@th20@@QAEXHHABUColor3@2@0@Z':0x00438CC0,
 '?set_duration@?$Interpolation@UAngle@th20@@@th20@@QAEXH@Z':0x0041DF50,
 '??_H@YGXPAXIIP6EPAX0@Z@Z':0x0040BC20,
}
ARRAY_CTOR_SYMBOL='??_H@YGXPAXIIP6EPAX0@Z@Z'
ARRAY_CTOR_SIZE=56

def verify_original():
 image,_=pe.verified_target();base,sections=pe.parse_sections(image);body=pe.raw_at(image,base,sections,ADDRESS,ORIGINAL_SIZE)
 assert hashlib.sha256(body).hexdigest()==ORIGINAL_SHA
 ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(body,ADDRESS));assert len(ins)==ORIGINAL_INSTRUCTIONS and sum(x.size for x in ins)==ORIGINAL_SIZE
 calls=[x for x in ins if x.size==5 and x.bytes[0]==0xE8]
 highlow=[x for x in pe.physical_highlow(image,base,sections) if ADDRESS<=x<ADDRESS+ORIGINAL_SIZE]
 assert len(calls)==ORIGINAL_CALLS and len(highlow)==ORIGINAL_HIGHLOW
 global ORIGINAL_CALL_TARGET_SEQUENCE
 ORIGINAL_CALL_TARGET_SEQUENCE=[(x.address+5+struct.unpack_from('<i',x.bytes,1)[0])&0xffffffff for x in calls]
 targets=collections.Counter(ORIGINAL_CALL_TARGET_SEQUENCE)
 dispatch_table=pe.raw_at(image,base,sections,DISPATCH_TABLE_ADDRESS,DISPATCH_TABLE_SIZE)
 assert hashlib.sha256(dispatch_table).hexdigest()==DISPATCH_TABLE_SHA256
 assert dispatch_table[0]==0 and dispatch_table[1]==0xa0 and dispatch_table[-1]==0x9f
 assert max(dispatch_table)==0xa0 and dispatch_table.count(0xa0)==475
 native_switch_table=pe.raw_at(image,base,sections,0x00435000,161*4)
 native_switch_entries=struct.unpack('<161I',native_switch_table)
 assert native_switch_entries[0xa0]==0x0042b8d3 and native_switch_entries[-1]==0x0042b8d3
 print(f'PASS original opcode sentinel table: {DISPATCH_TABLE_SIZE}B at 0x{DISPATCH_TABLE_ADDRESS:08X}, SHA-256 {DISPATCH_TABLE_SHA256}')
 print(f'PASS original Boss boundary/hash: {ORIGINAL_SIZE}B, {len(ins)} instructions, {len(calls)} E8, {len(highlow)} PE HIGHLOW')
 return targets

def candidate_call_target_sequence(relocations):
 units=tomllib.loads((ROOT/'config/match-units.toml').read_text())['units']
 symbol_to_address={u['symbol']:int(u['target_address']) for u in units.values() if u.get('symbol') and u.get('target_address') is not None}
 sequence=[];unknown=collections.Counter()
 for relocation in sorted((x for x in relocations if x['type']=='REL32'),key=lambda x:int(x['offset'])):
  symbol=relocation['symbol']
  match=re.search(r'(?:call|vm)_([0-9a-fA-F]{8})',symbol)
  if match:address=int(match.group(1),16)
  elif symbol=='@__security_check_cookie@4':address=SECURITY_COOKIE
  elif symbol in SPECIAL_CALL_TARGETS:address=SPECIAL_CALL_TARGETS[symbol]
  elif symbol in symbol_to_address:address=symbol_to_address[symbol]
  else:
   matches={value for key,value in symbol_to_address.items() if key and (key in symbol or symbol in key)}
   if len(matches)==1:address=matches.pop()
   else:unknown[symbol]+=1;continue
  sequence.append(address)
 assert not unknown,unknown
 return sequence

def candidate_call_targets(relocations):
 return collections.Counter(candidate_call_target_sequence(relocations))

def count_call_subsequence(sequence,pattern):
 pattern=tuple(pattern)
 return sum(tuple(sequence[i:i+len(pattern)])==pattern for i in range(len(sequence)-len(pattern)+1))

# Numeric case references in the binary comparisons are native compressed
# switch-table indices. Source-shape checks use the actual script opcodes.
def compile_candidate(original_targets):
 source=ROOT/'src/AnimationUpdate39470.cpp';text=source.read_text()
 assert 'DAT_' not in text,'raw decompiler global names remain in the VM source'
 cases=set(int(x,0) for x in re.findall(r'^\s*case\s+(-?0x[0-9a-fA-F]+|-?\d+)\s*:',text,re.M))
 image,_=pe.verified_target();base,sections=pe.parse_sections(image)
 native_opcode_map=pe.raw_at(image,base,sections,DISPATCH_TABLE_ADDRESS,DISPATCH_TABLE_SIZE)
 expected_opcodes={i-1 for i,x in enumerate(native_opcode_map) if x!=0xa0}
 assert len(cases)==161 and cases==expected_opcodes,(cases-expected_opcodes,expected_opcodes-cases)
 assert 'default: break;' in text and 'switch (instruction->opcode)' in text
 assert 'native_animation_opcode_dispatch_435284' not in text
 instruction_header=(ROOT/'src/AnmInstruction.hpp').read_text()
 assert 'struct AnmInstruction' in instruction_header
 assert 'offsetof(AnmInstruction, opcode) == 0' in instruction_header
 assert 'offsetof(AnmInstruction, byte_advance) == 2' in instruction_header
 assert 'offsetof(AnmInstruction, frame) == 4' in instruction_header
 assert 'offsetof(AnmInstruction, operand_flags) == 6' in instruction_header
 assert 'offsetof(AnmInstruction, first_operand) == 8' in instruction_header
 assert 'sizeof(AnmInstruction) == 12' in instruction_header
 assert 'timer_4d8++;\n    AnmInstruction *instruction;' in text
 assert 'local_e0' not in text
 assert re.search(r'AnmInstruction\s*\*\s*instruction',text)
 assert re.search(r'AnmInstruction\s*\*\s*scan_instruction',text)
 assert 'instruction->opcode' in text and 'instruction->frame' in text
 assert 'instruction->operand_flags' in text and 'instruction->byte_advance' in text
 assert 'if (base.field_28 < 0) goto LAB_00434fb5;' in text
 assert 'base.flags.bits_08.mode == 1' in text
 assert 'current_game_controller->animation_frozen() != 0) goto LAB_00434fb5;' in text
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_554 = this->integer_value((&instruction->first_operand)[0]);' in text
 assert 'base.flags.bits_02.bit_10 = 0;' in text
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_558 = this->integer_value((&instruction->first_operand)[0]);' in text
 assert 'local_57c = reinterpret_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470();\n        local_780 = this;' in text
 assert 'local_57c->spawn_child(local_558,local_780,0);' in text
 assert 'local_5a4 = reinterpret_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470();\n        local_5a0 = this;' in text
 assert 'local_5a4->spawn_child(local_100,local_5a0,4);' in text
 case24=text[text.index('case 0x82: {'):text.index('case 0x83: {')]
 assert 'local_748 = this->float_argument(' in case24 and 'local_74c = this->float_argument(' in case24
 assert case24.index('local_748 = this->float_argument(') < case24.index('local_74c = this->float_argument(')
 assert 'polar_components(local_74c,local_748,local_4e4,local_4e0);' in case24
 assert 'local_59c = reinterpret_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470();\n        local_598 = this;' in text
 assert 'local_59c->spawn_child(local_fc,local_598,2);' in text
 assert 'local_5ac = reinterpret_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470();\n        local_5a8 = this;' in text
 assert 'local_5ac->spawn_child(local_104,local_5a8,6);' in text
 assert 'local_5c0 = reinterpret_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470();\n        local_5bc = this;' in text
 assert 'local_5c0->spawn_child_and_update(local_118,local_5bc,0);' in text
 assert 'EffectInfo* const effect_info=particle_effect_info_for_session_437520(0);\n        Animation* const local_5c4 = this;' in text
 assert 'local_11c,*reinterpret_cast<const EffectParameters*>(local_5c4),this' in text
 case52=text[text.index('case 0x19a: {'):text.index('case 0x19b: {')]
 assert 'auto* local_tangent_start_owner = &base.interpolation_160;' in case52 and 'auto* local_tangent_end_owner = &base.interpolation_160;' in case52
 assert 'auto* local_mode_owner = &base.interpolation_160;' in case52
 assert 'Motion* local_start_owner = reinterpret_cast<Motion*>(&base.interpolation_160.start);' in case52 and 'local_start_owner->set_position(base.vector_38);' in case52
 assert 'base.interpolation_160.set_end({' in case52
 for mask in ('1U','4U','8U','0x10U'):
  assert f'(instruction->operand_flags & {mask}) != 0' in case52
 case63=text[text.index('case 0x1ab: {'):text.index('case 0x1ac: {')]
 for owner in ('local_duration_owner','local_tangent_start_owner','local_tangent_end_owner','local_mode_owner','local_start_owner','local_end_owner'):
  assert f'auto* {owner} = &base.interpolation_320;' in case63
 assert 'local_tangent_start_owner->set_tangent_start(0.0f);' in case63
 assert 'local_tangent_end_owner->set_tangent_end(0.0f);' in case63
 assert 'local_end_owner->set_end((instruction->operand_flags & 4U) != 0' in case63
 assert 'float local_2a0;' not in case63
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_29c = this->integer_value((&instruction->first_operand)[0]);' in case63
 assert 'local_768' not in case63
 assert 'Animation* local_564 = local_handle.resolve();' in text
 assert 'Animation* local_f4 = local_handle.resolve();' in text
 assert 'reinterpret_cast<volatile float*>' not in text
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_fc = this->integer_value((&instruction->first_operand)[0]);' in text
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_100 = this->integer_value((&instruction->first_operand)[0]);' in text
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_104 = this->integer_value((&instruction->first_operand)[0]);' in text
 assert 'local_5b4 = reinterpret_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470();\n        local_114 = this;' in text
 assert 'AnimationHandle local_handle = local_5b4->spawn_child_and_update(local_108,local_114,0);\n        local_114 = local_handle.resolve();' in text
 case47=text[text.index('case 0x13f: {'):text.index('case 0x12c: {')]
 assert 'if (instruction->frame <= static_cast<std::int32_t>(timer_4c8)) {' in text
 # A frame not yet due naturally falls through to the update epilogue.
 assert '      goto LAB_0042b831;\n      }\n    }\n  }\nLAB_00434dce:' in text
 assert 'vector_5bc += process_graphics.viewports[3].final_vector;' in text
 assert 'native_vector_5c5540' not in text
 assert text.count('base.vector_398.y=base.vectors_378[2].y-base.vectors_378[0].y;')==2
 assert 'static_cast<float>((local_5cc = this->rotation_z_value())) > -(native_pi / native_four)' in case47
 assert 'native_pi / native_four > (local_5d0 = this->rotation_z_value())' in case47
 assert 'base.flags.bits_02.bit_10 = 1;' in case47
 assert 'static_cast<float>((local_5e0 = this->rotation_z_value())) > -(native_pi / native_two) - native_pi / native_four' in case47
 for mask,index,local in ((1,0,'local_120'),(8,3,'local_124'),(4,2,'local_128'),(2,1,'local_12c')):
  operand_pattern=(r'if \(\(instruction->operand_flags & '+str(mask)+r'U\) != 0\) \{\s*'
                   +re.escape(local)+r' = this->integer_value\(\(&instruction->first_operand\)\['+str(index)+r'\]\);')
  assert re.search(operand_pattern,case47), (mask,index,local)
 assert 'local_d8 = this->field_5e0(this,local_d8);' in case47
 assert 'local_5e4' not in case47
 case23=text[text.index('case 0x4:'):text.index('case 0x7: {')]
 assert 'case 0x4:\n        base.flags.bits_02.bit_10 = 0;\n        [[fallthrough]];\n      case 0x3: {' in case23
 assert 'base.flags.bits_09.bit_0 = 1;' in case23
 assert 'base.flags.bits_09.bit_0 = 0;' in case23
 assert 'base.flags.bits_02.bit_10 = 1;' in case23
 assert 'scan_instruction = local_614->script(local_610);\n          while ((scan_instruction->opcode != 5 || (base.field_438 != scan_instruction->first_operand)) &&' in case23
 assert 'scan_instruction->first_operand == 0xffffffffU' in case23
 assert 'reinterpret_cast<Timer*>(this)->set_from_current(timer_4c8);' in case23
 assert 'switchD_0042b8cc_caseD_2' not in case23
 assert 'if (scan_instruction->opcode != 5) {' in case23
 assert 'if (local_f0 == nullptr) {' in case23
 assert 'if (instruction->opcode == 3) {' in case23
 assert 'timer_4c8--;\n                goto LAB_00434dce;' in case23
 assert 'else {\n                goto LAB_0042b831;\n              }\n            }\n            scan_instruction = local_f0;' in case23
 assert 'LAB_0042df8e:' in case23
 assert 'code_r0x0042df46:' not in case23
 case33_start=text.index('case 0xd5: {')
 case33=text[case33_start:text.index('LAB_00434d6a:',case33_start)]
 assert 'if ((instruction->operand_flags & 1U) != 0) {' in case33
 assert 'if ((instruction->operand_flags & 2U) != 0) {' in case33
 assert 'if (local_550 <= local_54c) goto LAB_00434d6a;' in case33
 case100=text[text.index('case 0x1ac: {'):text.index('case 0x12e: {')]
 assert 'auto* local_6ec = &base.interpolation_34c;' in case100
 assert 'float local_6f8;' not in case100 and 'float local_6f0;' not in case100
 assert 'local_tangent_start_owner->set_tangent_start(0.0f);' in case100
 assert 'local_tangent_end_owner->set_tangent_end(0.0f);' in case100
 assert 'auto* local_mode_owner = &base.interpolation_34c;' in case100
 assert 'local_mode_owner->set_mode((&instruction->first_operand)[1]);' in case100
 assert 'auto* local_start_owner = &base.interpolation_34c;' in case100
 assert 'local_start_owner->set_start(*&base.field_3a4);' in case100
 assert 'auto* local_end_owner = &base.interpolation_34c;' in case100
 assert 'local_end_owner->set_end((instruction->operand_flags & 4U) != 0' in case100
 assert 'float local_2a8;' not in case100
 assert 'local_708' not in case100
 assert 'if ((instruction->operand_flags & 1U) != 0) {' in case100
 assert '(instruction->operand_flags & 4U) != 0' in case100
 case50=text[text.index('case 0x198: {'):text.index('case 0x199: {')]
 assert case50.index('Color3 current_color') < case50.index('Color3 target_color') < case50.index('local_670 =') < case50.index('local_23c =')
 assert 'local_230' not in case50 and 'local_234' not in case50 and 'local_238' not in case50
 for mask,index in (('4U','2'),('8U','3'),('0x10U','4')):
  assert f'(instruction->operand_flags & {mask}) != 0' in case50
  assert f'this->integer_value((&instruction->first_operand)[{index}])' in case50
 assert 'if ((instruction->operand_flags & 1U) != 0) {' in case50
 assert 'interpolate_primary_rgb_438d50(\n            local_23c,local_670,current_color,target_color)' in case50
 case55=text[text.index('case 0x19d: {'):text.index('case 0x19e: {')]
 assert case55.index('Color3 current_color') < case55.index('Color3 target_color') < case55.index('local_678 =') < case55.index('local_254 =')
 assert 'local_248' not in case55 and 'local_24c' not in case55 and 'local_250' not in case55
 for mask,index in (('4U','2'),('8U','3'),('0x10U','4')):
  assert f'(instruction->operand_flags & {mask}) != 0' in case55
  assert f'this->integer_value((&instruction->first_operand)[{index}])' in case55
 assert 'if ((instruction->operand_flags & 1U) != 0) {' in case55
 assert 'interpolate_rgb_438cc0(\n            local_254,local_678,current_color,target_color)' in case55
 case78=text[text.index('case 0x1fa: {'):text.index('case 0x1f8: {')]
 assert 'local_5b4 = reinterpret_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470();\n        local_114 = this;' in case78
 assert 'AnimationHandle local_handle = local_5b4->spawn_child_and_update(local_108,local_114,0);' in case78
 assert 'local_114 = local_handle.resolve();' in case78
 case54=text[text.index('case 0x19c: {'):text.index('case 0x1b3: {')]
 assert 'Vector2 target_scale' not in case54
 assert 'base.vector_50,\n              {local_27c,local_278}' in case54
 assert 'if ((instruction->operand_flags & 4U) != 0)' in case54
 assert 'if ((instruction->operand_flags & 8U) != 0)' in case54
 assert '(instruction->operand_flags & 1U) != 0' in case54
 assert '{\n          this->interpolate_scale_range(\n              (instruction->operand_flags & 1U) != 0' in case54
 case6b=text[text.index('case 0x1b3: {'):text.index('case 0x1ae: {')]
 assert 'Vector2 target_scale' not in case6b
 assert 'base.vector_58,\n              {local_288,local_284}' in case6b
 assert 'if ((instruction->operand_flags & 4U) != 0)' in case6b
 assert 'if ((instruction->operand_flags & 8U) != 0)' in case6b
 assert '(instruction->operand_flags & 1U) != 0' in case6b
 assert '{\n          reinterpret_cast<NativeAnimationVector2ConfigView*>(this)->interpolate_secondary_scale_438db0(\n              (instruction->operand_flags & 1U) != 0' in case6b
 case66=text[text.index('case 0x1ae: {'):text.index('case 0x1ab: {')]
 assert 'Vector2 target_scale' not in case66
 assert 'base.vector_68,\n              {local_294,local_290}' in case66
 assert 'if ((instruction->operand_flags & 4U) != 0)' in case66
 assert 'if ((instruction->operand_flags & 8U) != 0)' in case66
 assert '(instruction->operand_flags & 1U) != 0' in case66
 assert '{\n          reinterpret_cast<NativeAnimationVector2ConfigView*>(this)->interpolate_uv_scale_438e30(\n              (instruction->operand_flags & 1U) != 0' in case66
 case71=text[text.index('case 0x1b9: {'):text.index('case 0x1b4: {')]
 for mask,local,index in ((4,'local_1c4',2),(2,'local_1c8',1),(1,'local_1cc',0)):
  assert f'if ((instruction->operand_flags & {mask}U) != 0) {{\n          {local} = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[{index}]);\n        }}\n        else {{\n          {local} = (reinterpret_cast<float*>(&instruction->first_operand)[{index}]);' in case71
 case4=text[text.index('case 0x6: {'):text.index('case 0x4:')]
 assert 'Timer& target_timer = timer_4c8;' in case4
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_1dc = this->integer_value((&instruction->first_operand)[0]);\n        }\n        else {\n          local_1dc = (&instruction->first_operand)[0];' in case4
 assert 'target_timer.add_unscaled(static_cast<float>(-static_cast<std::int32_t>(local_1dc)))' in case4
 case6=text[text.index('case 0x64: {'):text.index('case 0x65: {')]
 assert 'if ((instruction->operand_flags & 2U) != 0) {\n          local_418 = this->integer_value((&instruction->first_operand)[1]);\n        }\n        else {\n          local_418 = (&instruction->first_operand)[1];' in case6
 assert 'integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0)' in case6
 source_case_matches=list(re.finditer(r'^\s*case\s+(0x[0-9a-fA-F]+|[0-9]+)\s*:\s*\{',text,re.M))
 source_case_blocks={}
 for i,match in enumerate(source_case_matches):
  value=int(match.group(1),0)
  end=source_case_matches[i+1].start() if i+1<len(source_case_matches) else len(text)
  source_case_blocks[native_opcode_map[value+1]]=text[match.start():end]
 for dispatch_case in range(8,28):
  block=source_case_blocks[dispatch_case]
  assert ('integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0]' in block
          or 'float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0]' in block),dispatch_case
  conversion_count=len(re.findall(r'if \(\(instruction->operand_flags & [^\n]+\) != 0\)',block))
  assert conversion_count==(1 if dispatch_case<17 else 2),(dispatch_case,conversion_count)
 for dispatch_case in (7,*range(0x1c,0x24),0x27):
  block=source_case_blocks[dispatch_case]
  assert ('integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0]' in block
          or 'float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0]' in block),dispatch_case
  conversion_count=len(re.findall(r'if \(\(instruction->operand_flags & [^\n]+\) != 0\)',block))
  assert conversion_count==1,(dispatch_case,conversion_count)
 case24=text[text.index('case 0x82: {'):text.index('case 0x83: {')]
 assert 'local_748 = this->float_argument(' in case24
 assert 'local_74c = this->float_argument(' in case24
 case53=text[text.index('case 0x19b: {'):text.index('case 0x19c: {')]
 assert 'auto* local_duration_owner = &base.interpolation_1b4;' in case53
 assert case53.index('auto* local_duration_owner') < case53.index('local_duration_owner->set_duration(')
 assert 'local_duration_owner->set_duration(\n            (instruction->operand_flags & 1U) != 0' in case53
 assert 'base.interpolation_1b4.set_end(Angle(\n            (instruction->operand_flags & 4U) != 0' in case53
 case50=text[text.index('case 0x198: {'):text.index('case 0x199: {')]
 assert 'Color3 current_color(base.channels_490.red,base.channels_490.green,base.channels_490.blue);' in case50
 assert 'Color3 target_color(' in case50
 assert 'local_230' not in case50 and 'local_234' not in case50 and 'local_238' not in case50
 assert case50.index('Color3 target_color(') < case50.index('local_670 =')
 assert '(instruction->operand_flags & 4U) != 0' in case50
 assert '(instruction->operand_flags & 8U) != 0' in case50
 assert '(instruction->operand_flags & 0x10U) != 0' in case50
 assert '(instruction->operand_flags & 1U) != 0' in case50
 case69=text[text.index('case 0x1b1: {'):text.index('case 0x1a4: {')]
 for owner in ('local_duration_owner','local_tangent_start_owner','local_tangent_end_owner','local_mode_owner','local_end_owner'):
  assert f'auto* {owner} = &base.interpolation_8c;' in case69
 assert 'Motion* local_start_owner = reinterpret_cast<Motion*>(&base.interpolation_8c);' in case69
 assert 'Motion* local_start_owner_alt = reinterpret_cast<Motion*>(&base.interpolation_8c);' in case69
 assert 'local_start_owner->set_position(base.vector_2c);' in case69
 assert 'local_start_owner_alt->set_position(base.vector_484);' in case69
 assert 'if ((instruction->operand_flags & 1U) != 0) {\n          local_1fc = this->integer_value((&instruction->first_operand)[0]);' in case69
 assert 'polar(local_b4,' in case69
 assert case69.index('polar(local_b4,') < case69.index('local_b4.z = 0.0f;') < case69.index('local_end_owner->set_end(')
 assert 'local_200' not in case69 and 'local_204' not in case69
 assert '(instruction->operand_flags & 4U) != 0' in case69
 assert '(instruction->operand_flags & 8U) != 0' in case69
 assert '? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])' in case69
 assert '? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3])' in case69
 assert case69.index('polar(local_b4,') < case69.index('auto* local_end_owner = &base.interpolation_8c;')
 assert 'local_end_owner->set_end(*reinterpret_cast<const Vector3*>(&local_b4));' in case69
 case9e=text[text.index('case 0x279: {'):text.index('case 0x27a: {')]
 assert 'if ((instruction->operand_flags & 1U) != 0)' in case9e
 assert 'local_2b0 = this->integer_value((&instruction->first_operand)[0]);' in case9e
 assert 'this->allocate_geometry(local_2b0 * sizeof(SpriteTexturedVertex) * 2);' in case9e
 assert 'base.variables.field_00 = (instruction->operand_flags & 1U) != 0' in case9e
 assert '? this->integer_value((&instruction->first_operand)[0])' in case9e
 assert 'local_2b4' not in case9e
 case9f=text[text.index('case 0x27a: {'):text.index('case 0x259: {')]
 assert 'this->allocate_geometry(0x54);' in case9f
 assert 'base.variables.field_10 = (instruction->operand_flags & 1U) != 0' in case9f
 assert '? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0])' in case9f
 assert 'local_2b8' not in case9f
 case25=text[text.index('case 0x83: {'):text.index('case 0x1b6: {')]
 assert 'float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0]' in case25
 assert 'float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[1]' in case25
 assert 'local_4f0 = (instruction->operand_flags & 4U) != 0' in case25
 assert '? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])' in case25
 assert 'float sampled_outer_radius = (instruction->operand_flags & 8U) != 0' in case25
 assert '? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3])' in case25
 assert 'local_4e8' not in case25 and 'local_4ec' not in case25
 assert 'local_75c = (sampled_outer_radius - local_4f0) * native_polygon_random_5ba4c4.signed_unit() + local_4f0;' in case25
 for forbidden in ('__asm','__declspec(naked)','_emit','__nop'):
  assert forbidden not in text,forbidden
 obj=ROOT/'build/gptweb-animation-vm-boss/AnimationUpdate39470.obj';obj.parent.mkdir(parents=True,exist_ok=True)
 flags=['/nologo','/c','/std:c++20','/Od','/Ob0','/GS','/Gy','/Zl','/arch:SSE2','/fp:precise','/sdl','/EHsc']
 subprocess.run([str(ROOT/'scripts/compile-probe.sh'),str(source),str(obj),*flags],cwd=ROOT,check=True)
 body,relocations=cf.object_function(obj,SYMBOL,CANDIDATE_SIZE)
 # A natural Vector3[4] declaration emits the compiler's array-construction
 # helper. Its complete 56-byte body is identical to original game helper
 # 0x0040BC20, including the indirect constructor call and RET 0x10.
 array_ctor,_=cf.object_function(obj,ARRAY_CTOR_SYMBOL,ARRAY_CTOR_SIZE)
 image,_=pe.verified_target();base,sections=pe.parse_sections(image)
 original_array_ctor=pe.raw_at(image,base,sections,0x0040BC20,ARRAY_CTOR_SIZE)
 assert array_ctor==original_array_ctor,'native Vector3 array-constructor helper differs from original 0x0040BC20'
 print(f'PASS natural Vector3[4] constructor helper: {ARRAY_CTOR_SIZE}/{ARRAY_CTOR_SIZE} bytes exact to original 0x0040BC20')
 # MSVC emits the 161-entry switch dispatch table as a trailing COFF
 # contribution with one DIR32 relocation per case label. Do not disassemble
 # these 644 bytes as fake x86 instructions.
 label_relocs=sorted(int(x['offset']) for x in relocations
                     if x['type']=='DIR32' and x['symbol'].startswith('$LN'))
 assert len(label_relocs)==CANDIDATE_JUMP_TABLE_ENTRIES+2,len(label_relocs)
 jump_table=label_relocs[-CANDIDATE_JUMP_TABLE_ENTRIES:]
 assert jump_table==list(range(jump_table[0],jump_table[0]+4*CANDIDATE_JUMP_TABLE_ENTRIES,4))
 assert jump_table[-1]+4==len(body)-DISPATCH_TABLE_SIZE
 generated_map=body[jump_table[-1]+4:]
 assert generated_map==native_opcode_map
 assert hashlib.sha256(generated_map).hexdigest()==DISPATCH_TABLE_SHA256
 assert jump_table[0]==CANDIDATE_CODE_SIZE
 print('PASS compiler-generated sparse opcode map: all 636 native bytes, 161 relocation-bearing jump slots')
 switch_label_rows=sorted((x for x in relocations if x['type']=='DIR32' and x['symbol'].startswith('$LN')),key=lambda x:int(x['offset']))[-CANDIDATE_JUMP_TABLE_ENTRIES:]
 candidate_case_labels=[int(x['section_delta']) for x in switch_label_rows]
 assert candidate_case_labels[0]==0x308 and candidate_case_labels[-1]==0x303
 assert len(set(candidate_case_labels))==161
 assert {int(x['section_delta']) for x in relocations if x['type']=='DIR32' and int(x['offset']) in label_relocs[:2]}=={jump_table[0],jump_table[-1]+4}
 candidate_case2_size=min(v for v in candidate_case_labels if v>candidate_case_labels[2])-candidate_case_labels[2]
 candidate_case3_size=min(v for v in candidate_case_labels if v>candidate_case_labels[3])-candidate_case_labels[3]
 native_switch=struct.unpack('<161I',pe.raw_at(image,base,sections,0x00435000,161*4))
 native_case2_raw_size=min(v for v in native_switch if v>native_switch[2])-native_switch[2]
 native_case2_unowned_ranges=((0x0042DE06,0x0042DE0B),(0x0042DF6F,0x0042DF71))
 native_case2_unowned_size=sum(end-start for start,end in native_case2_unowned_ranges)
 native_case2_size=native_case2_raw_size-native_case2_unowned_size
 native_case3_size=min(v for v in native_switch if v>native_switch[3])-native_switch[3]
 assert (native_case2_raw_size,native_case2_unowned_size,native_case2_size,native_case3_size)==(635,7,628,27)
 assert (candidate_case2_size,candidate_case3_size)==(635,27),(candidate_case2_size,candidate_case3_size)
 native_case3_start=native_switch[3]
 native_case3_end=min(v for v in native_switch if v>native_case3_start)
 candidate_case3_start=candidate_case_labels[3]
 candidate_case3_end=min(v for v in candidate_case_labels if v>candidate_case3_start)
 native_case3_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(pe.raw_at(image,base,sections,native_case3_start,native_case3_end-native_case3_start),native_case3_start))
 candidate_case3_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(body[candidate_case3_start:candidate_case3_end],candidate_case3_start))
 def normalize_case3(ins):
  return [(x.mnemonic,re.sub(r'\[ebp\s*[-+]\s*0x[0-9a-fA-F]+\]','[ebp - SLOT]',x.op_str)) for x in ins]
 assert normalize_case3(native_case3_ins)==normalize_case3(candidate_case3_ins)
 # The original Ghidra function-body membership excludes two unreachable
 # jumps (at 0x42DE06 and 0x42DF6F), but the compiler contribution contains
 # them. The restored natural if/else paths emit both without padding.
 # Compare the entire raw interval, with real local branch destinations.
 native_case2_start=native_switch[2]
 native_case2_end=min(v for v in native_switch if v>native_case2_start)
 detail_cs=Cs(CS_ARCH_X86,CS_MODE_32); detail_cs.detail=True
 native_case2_ins=list(detail_cs.disasm(pe.raw_at(image,base,sections,native_case2_start,native_case2_raw_size),native_case2_start))
 candidate_case2_start=candidate_case_labels[2]
 candidate_case2_end=min(v for v in candidate_case_labels if v>candidate_case2_start)
 candidate_case2_ins=list(detail_cs.disasm(body[candidate_case2_start:candidate_case2_end],candidate_case2_start))
 assert len(native_case2_ins)==len(candidate_case2_ins)==129
 candidate_external_targets=collections.Counter(
  operand.imm for insn in candidate_case2_ins if insn.mnemonic.startswith('j')
  for operand in insn.operands if operand.type==2 and not candidate_case2_start<=operand.imm<candidate_case2_end)
 assert len(candidate_external_targets)==3,candidate_external_targets
 assert candidate_external_targets[candidate_case2_end]==1
 candidate_epilogue_target=candidate_external_targets.most_common(1)[0][0]
 candidate_dispatch_target=next(target for target in candidate_external_targets if target not in (candidate_epilogue_target,candidate_case2_end))
 def native_case2_target(target):
  if target==0x00434DCE: return ('external','epilogue')
  if target==0x0042B831: return ('external','dispatch')
  if target==native_case2_end: return ('external','next case')
  if native_case2_start<=target<native_case2_end: return ('local',target-native_case2_start)
  return ('external',target)
 def candidate_case2_target(target):
  if target==candidate_epilogue_target: return ('external','epilogue')
  if target==candidate_dispatch_target: return ('external','dispatch')
  if target==candidate_case2_end: return ('external','next case')
  if candidate_case2_start<=target<candidate_case2_end: return ('local',target-candidate_case2_start)
  return ('external',target)
 def normalize_case2_instruction(insn,target_mapper):
  operands=[]
  for operand in insn.operands:
   if operand.type==1: operands.append(('reg',insn.reg_name(operand.reg),operand.size))
   elif operand.type==2:
    if insn.mnemonic=='call': operands.append(('call',))
    elif insn.mnemonic.startswith('j'): operands.append(('target',target_mapper(operand.imm)))
    else: operands.append(('imm',operand.imm,operand.size))
   elif operand.type==3:
    mem=operand.mem; base_name=insn.reg_name(mem.base) if mem.base else ''
    index_name=insn.reg_name(mem.index) if mem.index else ''
    displacement='LOCAL' if base_name=='ebp' else mem.disp
    operands.append(('mem',base_name,index_name,mem.scale,displacement,operand.size))
   else: operands.append(('other',operand.type,operand.size))
  return (insn.mnemonic,insn.size,tuple(operands))
 native_case2_normalized=[normalize_case2_instruction(x,native_case2_target) for x in native_case2_ins]
 candidate_case2_normalized=[normalize_case2_instruction(x,candidate_case2_target) for x in candidate_case2_ins]
 assert native_case2_normalized==candidate_case2_normalized,'complete opcode 2 instruction stream differs from candidate'
 assert [x.address-native_case2_start for x in native_case2_ins if x.mnemonic=='call']==[x.address-candidate_case2_start for x in candidate_case2_ins if x.mnemonic=='call']==[67,124,163,428,493,561]
 for off,size in ((0x53,5),(0x1bc,2)):
  for block,start in ((native_case2_ins,native_case2_start),(candidate_case2_ins,candidate_case2_start)):
   jump=next(x for x in block if x.address==start+off)
   assert jump.mnemonic=='jmp' and jump.size==size
 print('PASS complete 635-byte scan block: all 129 normalized forms, branch destinations and six native E8 sites, including both compiler-generated unreachable jumps')
 jump_table_size=4*CANDIDATE_JUMP_TABLE_ENTRIES
 code=body[:jump_table[0]]
 ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(code,0))
 assert len(ins)>=3 and ins[0].mnemonic=='push' and ins[1].mnemonic=='mov' and ins[2].mnemonic=='sub'
 frame_match=re.fullmatch(r'esp,\s*0x([0-9a-fA-F]+)',ins[2].op_str)
 assert frame_match,ins[2].op_str
 candidate_frame=int(frame_match.group(1),16)
 assert candidate_frame==CANDIDATE_STACK_FRAME,hex(candidate_frame)
 calls=[x for x in ins if x.size==5 and x.bytes[0]==0xE8]
 rel32=[x for x in relocations if x['type']=='REL32']
 assert len(body)==CANDIDATE_SIZE and len(code)==CANDIDATE_CODE_SIZE and len(ins)==CANDIDATE_INSTRUCTIONS and len(calls)==CANDIDATE_CALLS,(len(body),len(code),len(ins),len(calls))
 assert len(rel32)==CANDIDATE_CALLS,(len(rel32),CANDIDATE_CALLS)
 assert sum(x.size for x in ins)==len(code)
 original_body=pe.raw_at(image,base,sections,ADDRESS,ORIGINAL_SIZE)
 native_instruction_stream=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(original_body,ADDRESS))
 native_calls=[x.address-ADDRESS for x in native_instruction_stream if x.size==5 and x.bytes[0]==0xE8]
 candidate_calls=[x.address for x in calls]  # candidate disassembly is based at code offset zero
 assert len(native_calls)==len(candidate_calls)==505
 assert native_calls[41]==0xA1F and native_calls[42]==0xA27
 assert candidate_calls[41]==0xA1E and candidate_calls[42]==0xA26
 assert original_body[0xA24:0xA27]==bytes.fromhex('8d4d80')  # original resolves through the returned handle's stack address
 candidate_label_entries=sorted((int(x['offset']),x) for x in relocations if x['type']=='DIR32' and x['symbol'].startswith('$LN'))[-CANDIDATE_JUMP_TABLE_ENTRIES:]
 # Check the raw-vs-integer operand branch at its owning opcode, not at a
 # whole-function byte offset that shifts when earlier locals are recovered.
 for dispatch_case in (0x73,0x75):
  case_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  case_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                if int(x['section_delta'])>case_start),default=CANDIDATE_CODE_SIZE)
  case_ins=list(detail_cs.disasm(body[case_start:case_end],case_start))
  assert any(x.mnemonic=='and' and x.op_str.endswith(', 1') and
             i+1<len(case_ins) and case_ins[i+1].mnemonic=='je'
             for i,x in enumerate(case_ins)),(dispatch_case,[(x.mnemonic,x.op_str) for x in case_ins[:8]])
 assert native_calls[16]==0x415 and candidate_calls[16]==0x414
 assert native_calls[18]==0x468 and candidate_calls[18]==0x467
 assert native_calls[19]==0x4d1 and candidate_calls[19]==0x4D0
 assert native_calls[24]==0x60d and candidate_calls[24]==0x60C
 assert native_calls[25]==0x676 and candidate_calls[25]==0x675
 assert native_calls[31]==0x7f1 and candidate_calls[31]==0x7F0
 native_switch_entries=struct.unpack('<161I',pe.raw_at(image,base,sections,0x00435000,161*4))
 # This is a stack-home check on the normal locked build, independent of
 # the diagnostic /Zi record extraction. All six reference-bound constructor
 # temporaries must be re-addressed at their actual native EBP displacements.
 assert ins[8].mnemonic=='mov' and ins[8].op_str=='dword ptr [ebp - 0xc4], ecx'
 nentry=list(detail_cs.disasm(original_body[:0x308],ADDRESS))
 centry=list(detail_cs.disasm(body[:0x308],0))
 assert nentry[8].op_str==centry[8].op_str
 def instruction_home_stores(block):
  return [x.op_str for x in block if x.mnemonic=='mov' and x.op_str.startswith('dword ptr [ebp - 0xc0], ')]
 assert instruction_home_stores(nentry)==instruction_home_stores(centry)
 assert len(instruction_home_stores(centry))==2
 def local_lea_homes(block):
  return [-operand.mem.disp for x in block if x.mnemonic=='lea'
          for operand in x.operands if operand.type==3 and operand.mem.base
          and x.reg_name(operand.mem.base)=='ebp' and not operand.mem.index]
 for op,homes in (
     (0x4f,[0x7c8,0x7c8]),(0x5c,[0x8c,0x98,0x8c,0x98,0x7d4,0x7d4]),
     (0x52,[0x7e0,0x7e0]),(0x54,[0x790,0x790]),(0x6b,[0x798,0x798]),
     (0x66,[0x7a0,0x7a0]),(0x48,[0x7ec,0x7f8]),(0x71,[0x804]),
     (0x77,[0x78,0x78]),(0x7c,[0x7c,0x7c]),(0x78,[0x80,0x80,0xa4,0xa4])):
  ns=native_switch_entries[op];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert local_lea_homes(nb)==local_lea_homes(cb)==homes,(hex(op),local_lea_homes(nb),local_lea_homes(cb))
  if op in (0x54,0x6b,0x66):
   assert [x.address-ns for x in nb if x.size==5 and x.bytes[0]==0xe8]==[x.address-cs for x in cb if x.size==5 and x.bytes[0]==0xe8]
 print('PASS native this/instruction stack homes, six reference-bound aggregate temporary homes, tangent vectors and all three returned-handle slots')

 # Recover the original helper-first operand branches, including their
 # conditional destinations and every owning block's relative E8 site.
 selector_cases=(0x4A,0x6A,0x65,0x4B,0x4C,0x4D,0x4E,
                 0x49,0x57,0x58,0x59,0x6C,0x51,0x56)
 def selector_signature(block_ins,start,end):
  return (end-start,len(block_ins),
          [(x.address-start,x.mnemonic,int(x.op_str,0)-start)
           for x in block_ins if x.mnemonic.startswith('j') and x.mnemonic!='jmp'],
          [x.address-start for x in block_ins if x.size==5 and x.bytes[0]==0xe8])
 for op in selector_cases:
  ns=native_switch_entries[op]
  ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta'])
  ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  native_sig=selector_signature(list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns)),ns,ne)
  candidate_sig=selector_signature(list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(body[cs:ce],cs)),cs,ce)
  assert native_sig==candidate_sig,(hex(op),native_sig,candidate_sig)
 print('PASS 14 scale/color/vector operand blocks: native conditional destinations and local call offsets')
 # Shape, child/effect and comparison selectors: compare the complete
 # local conditional-control-flow signatures, not just the branch counts.
 for op in (0x76,0x7a,0x80,0x83,0x84,0x85,0x8a,0x89,0x81,0x94,0x95,0x96,0x97,0x98,0x82,0x88,0x8c,0x8d,0x8e,0x90,0x91,0x92,0x93,0x99,0x9a,0x9b,0x9c,0x9d,0x8b,0x79,0x28,0x29,0x2a,0x2b,0x2c,0x2d,0x2e,0x2f,0x31):
  ns=native_switch_entries[op]
  ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta'])
  ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert selector_signature(nb,ns,ne)==selector_signature(cb,cs,ce),hex(op)
 print('PASS 39 additional shape, child/effect and comparison operand blocks: native conditional destinations and 101 local E8 sites')
 for op in (0x30,0x32):
  ns=native_switch_entries[op];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert selector_signature(nb,ns,ne)==selector_signature(cb,cs,ce),hex(op)
  def signed_form(x,start):
   if x.mnemonic=='call':return (x.mnemonic,x.size,'call')
   if x.mnemonic.startswith('j'):
    target=int(x.op_str,0)
    return (x.mnemonic,x.size,target-start if start<=target<start+183 else 'exit')
   return (x.mnemonic,x.size,re.sub(r'\[ebp\s*[-+]\s*0x[0-9a-fA-F]+\]','[ebp-SLOT]',x.op_str))
  assert [signed_form(x,ns) for x in nb]==[signed_form(x,cs) for x in cb],hex(op)
 print('PASS signed compare opcodes 0x30/0x32: all 84 normalized instruction forms and signed branch polarity')
 # Child-vector construction uses the first and second float operands in
 # braced-initializer order, after the integer spawn selector.
 ns=native_switch_entries[0x78];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x78][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert selector_signature(nb,ns,ne)==selector_signature(cb,cs,ce)
 assert [x.address-cs for x in cb if x.size==5 and x.bytes[0]==0xe8]==[6,69,132,140,198,285,368,390]
 print('PASS opcode 0x78: native helper-first child and coordinate operand selectors, all eight local call offsets')



 # Directional sprite selection: the third interval is NEGATIVE three
 # quarters of pi. Pin the ordered COMISS branches and native sign-mask
 # arithmetic, not merely the number of calls or the overall extent.
 ns=native_switch_entries[0x47];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x47][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert (ne-ns,len(nb),ce-cs,len(cb))==(920,183,920,183)
 expected_jcc=['jbe','jbe','je','jb','jbe','je','jb','jbe','je','je','je','jge']
 assert [x.mnemonic for x in nb if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==[x.mnemonic for x in cb if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==expected_jcc
 for block in (nb,cb):
  assert [block[i+1].mnemonic for i,x in enumerate(block[:-1]) if x.mnemonic=='comiss']==['jbe','jbe','jb','jbe','jb','jbe']
  assert sum(x.mnemonic=='xorps' for x in block)==3
  assert sum(x.mnemonic=='subss' for x in block)==sum(x.mnemonic=='addss' for x in block)==1
 assert [x.address-cs for x in cb if x.size==5 and x.bytes[0]==0xe8]==[x.address-ns for x in nb if x.size==5 and x.bytes[0]==0xe8]
 print('PASS opcode 0x47: ordered sprite sectors, negative three-quarter-pi bound, all six COMISS branch forms and all 15 native local E8 offsets')
 # Both position destinations must evaluate all three operands in native order.
 native_case48_start=native_switch_entries[0x48]
 native_case48_end=min(x for x in native_switch_entries if x>native_case48_start)
 candidate_case48_start=int(candidate_label_entries[0x48][1]['section_delta'])
 candidate_case48_end=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>candidate_case48_start)
 n48=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(pe.raw_at(image,base,sections,native_case48_start,native_case48_end-native_case48_start),native_case48_start))
 c48=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(body[candidate_case48_start:candidate_case48_end],candidate_case48_start))
 assert (native_case48_end-native_case48_start,len(n48))==(candidate_case48_end-candidate_case48_start,len(c48))==(717,159)
 assert [x.address-native_case48_start for x in n48 if x.size==5 and x.bytes[0]==0xE8]==[x.address-candidate_case48_start for x in c48 if x.size==5 and x.bytes[0]==0xE8]==[70,157,245,334,415,502,590,679]
 print('PASS opcode 0x48: both Vector3 assignments match all eight native local call offsets, 717B/159 heads')
 # Native dispatch compares the sign-extended opcode plus one as unsigned.
 # A signed upper-bound test would permit malformed negative table indexes.
 native_dispatch_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(pe.raw_at(image,base,sections,0x0042B895,0x3e),0x0042B895))
 assert any(x.mnemonic=='cmp' and x.op_str.endswith(', 0x27b') and native_dispatch_ins[i+1].mnemonic=='ja' for i,x in enumerate(native_dispatch_ins[:-1]))
 candidate_dispatch_ins=[x for x in ins if x.address<candidate_case48_start]
 assert any(x.mnemonic=='cmp' and x.op_str.endswith(', 0x27b') and candidate_dispatch_ins[i+1].mnemonic=='ja' and int(candidate_dispatch_ins[i+1].op_str,0)==0x303 for i,x in enumerate(candidate_dispatch_ins[:-1])), 'compiler sparse dispatch must reject negative indexes via unsigned bounds'
 ndispatch=list(detail_cs.disasm(original_body[0x2c5:0x308],0x2c5))
 cdispatch=list(detail_cs.disasm(body[0x2c5:0x308],0x2c5))
 assert [(x.address,x.mnemonic,x.size) for x in ndispatch]==[(x.address,x.mnemonic,x.size) for x in cdispatch]
 assert sum(x.mnemonic=='jmp' for x in cdispatch)==2
 print('PASS natural sparse switch entry: native range check, lookup, jump-table dispatch and default branch boundaries')
 # Sprite callback paths must precede the ordinary paths, and the RNG
 # must run after the two operand conversions in both random-sprite arms.
 # All direct and indirect calls remain present. The one-byte block drift
 # is an instruction encoding difference, not a missing call or branch.
 for opcode,extent,heads,call_offsets,branches in (
     (0x34,386,85,[100,208,272,301,315,346,364],['je','je','je','jge']),
     (0x35,583,129,[104,181,223,310,387,429,469,498,512,543,561],['je','je','je','je','je','jge'])):
  ns=native_switch_entries[opcode]
  ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[opcode][1]['section_delta'])
  ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert (ne-ns,len(nb),ce-cs,len(cb))==(extent,heads,extent,heads)
  assert [x.address-ns for x in nb if x.size==5 and x.bytes[0]==0xE8]==call_offsets
  assert [x.address-cs for x in cb if x.size==5 and x.bytes[0]==0xE8]==call_offsets
  assert [x.mnemonic for x in nb if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==[x.mnemonic for x in cb if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==branches
  assert sum(x.mnemonic=='call' and x.bytes[0]!=0xe8 for x in nb)==sum(x.mnemonic=='call' and x.bytes[0]!=0xe8 for x in cb)==1
  if opcode==0x35:
   assert sum(x.mnemonic=='div' for x in nb)==sum(x.mnemonic=='div' for x in cb)==2
 print('PASS opcodes 0x34/0x35: native callback-first branch order, all 18 direct calls and two indirect callbacks; both block extents and local call offsets match')
 for opcode,nsz,csz,nh,ch in ((0x3e,71,72,15,16),(0x39,50,50,11,11),(0x3a,47,48,11,11),(0x3f,49,48,11,11),(0x6e,54,54,12,12),(0x5f,57,58,13,13)):
  ns=native_switch_entries[opcode]
  ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[opcode][1]['section_delta'])
  ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert (ne-ns,ce-cs,len(nb),len(cb))==(nsz,csz,nh,ch)
  assert not any(x.mnemonic.startswith('call') for x in nb+cb)
  if opcode==0x6e:
   assert [(x.mnemonic,x.size,re.sub(r'\[ebp\s*[-+]\s*0x[0-9a-fA-F]+\]','[ebp-SLOT]',x.op_str) if not x.mnemonic.startswith('j') else 'JUMP') for x in nb]==[(x.mnemonic,x.size,re.sub(r'\[ebp\s*[-+]\s*0x[0-9a-fA-F]+\]','[ebp-SLOT]',x.op_str) if not x.mnemonic.startswith('j') else 'JUMP') for x in cb]
 print('PASS six native flag-write shapes: typed bitfields restore the byte-register operations and indexed operand loads')
 # Opcode 0x13B uses the existing bit_24 view. The complete block matches
 # with real EBP homes and register names, not merely normalized stack slots.
 ns=native_switch_entries[0x43];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x43][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert (ne-ns,len(nb),ce-cs,len(cb))==(62,13,62,13)
 assert [(x.mnemonic,x.size,x.op_str) for x in nb[:-1]]==[(x.mnemonic,x.size,x.op_str) for x in cb[:-1]]
 assert nb[-1].mnemonic==cb[-1].mnemonic=='jmp' and nb[-1].size==cb[-1].size==5
 print('PASS script opcode 0x13B: all 13 native instruction forms, actual stack homes and registers; only exit displacement differs')
 # The high-three-bit byte field is consumed by the native draw path.
 # Its true field assignment restores the missing low-three-bit mask
 # and original byte operand stride. Only the cyclic allocation of
 # EAX/ECX/EDX differs, not the stack homes or byte memory operands.
 ns=native_switch_entries[0x60];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x60][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert (ne-ns,len(nb),ce-cs,len(cb))==(57,13,57,13)
 reg_cycle={'eax':'ecx','ecx':'edx','edx':'eax','al':'cl','cl':'dl','dl':'al'}
 def cycle_operand(op):
  return re.sub(r'\b(?:eax|ecx|edx|al|cl|dl)\b',lambda m:reg_cycle[m.group(0)],op)
 assert [(x.mnemonic,x.op_str) for x in nb[:-1]]==[(x.mnemonic,cycle_operand(x.op_str)) for x in cb[:-1]]
 assert nb[-1].mnemonic==cb[-1].mnemonic=='jmp'
 # Adjacent script opcode 0x133 materializes its source bit before the
 # destination word read. The OR destination register remains nonexact.
 ns=native_switch_entries[0x3b];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x3b][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert (ne-ns,len(nb),ce-cs,len(cb))==(62,13,61,13)
 for block in (nb,cb):
  assert [x.mnemonic for x in block]==['mov','imul','mov','movzx','and','shl','mov','mov','and','or','mov','mov','jmp']
  assert block[0].op_str.endswith(', 1') and block[3].op_str.endswith(' + 8]')
  assert block[4].op_str.endswith(', 1') and block[5].op_str.endswith(', 9')
  assert block[7].op_str.endswith(' + 0x49c]') and block[8].op_str.endswith(', 0xfffffdff')
 print('PASS script opcodes 0x1A8/0x133: native byte-field truncation and source-bit-first word update; remaining register differences explicit')
 # Mode bytes are the low byte of a 32-bit script operand. MSVC's native
 # scaled index uses word stride 4 and shift 0, not byte stride 1/shift 2.
 ns=native_switch_entries[0x37];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x37][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert (ne-ns,len(nb),ce-cs,len(cb))==(35,7,35,7)
 assert nb[0].mnemonic==cb[0].mnemonic=='mov' and nb[0].op_str.endswith(', 4') and cb[0].op_str.endswith(', 4')
 for op,off in ((0x50,0x137),(0x51,0x5d),(0x55,0x137),(0x56,0x5d),(0x54,0xe4),(0x6b,0xe4),(0x66,0xe4)):
  ns=native_switch_entries[op];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  for block,start in ((nb,ns),(cb,cs)):
   i=next(i for i,x in enumerate(block) if x.address-start==off)
   assert block[i].mnemonic=='mov' and block[i].op_str.endswith(', 4'),(hex(op),block[i].op_str)
   assert block[i+1].mnemonic=='shl' and block[i+1].op_str.endswith(', 0')
   assert any(x.mnemonic=='movzx' and 'byte ptr' in x.op_str for x in block[i+2:i+5])
 print('PASS eight native word-stride low-byte operands: flag, color, alpha and scale mode reads')
 # A const script operand read is a real value load, not a writeable
 # lvalue. It restores the native stack-argument reservation schedule.
 def float_reservation_count(block):
  return sum(x.mnemonic=='push' and x.op_str=='ecx'
             and block[i+1].mnemonic=='movss'
             and block[i+1].op_str.startswith('xmm0, dword ptr [')
             and block[i+2].mnemonic=='movss'
             and block[i+2].op_str=='dword ptr [esp], xmm0'
             for i,x in enumerate(block[:-2]))
 ncount=float_reservation_count(native_instruction_stream)
 ccount=float_reservation_count(ins)
 assert ncount==ccount,(ncount,ccount)
 assert len(re.findall(r'this->float_value\(reinterpret_cast<const float\*>\(&instruction->first_operand\)\[\d+\]\)',text))==156
 print(f'PASS native float operand reservation schedule: {ncount} push-before-indexed-load sites')
 # Four arithmetic opcode results stay in XMM0 until the destination
 # reference's arguments have been evaluated, then spill across the call.
 for op,arith,home in ((0x13,'addss',0x70c),(0x15,'subss',0x710),(0x17,'mulss',0x714),(0x19,'divss',0x718)):
  ns=native_switch_entries[op];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert (ne-ns,len(nb),ce-cs,len(cb))==(258,55,258,55)
  for block,start in ((nb,ns),(cb,cs)):
   seq=block[-16:]
   assert seq[0].mnemonic==arith
   assert seq[1].mnemonic=='push' and seq[1].op_str=='0'
   spill=next(x for x in seq if x.mnemonic=='movss' and x.op_str==f'dword ptr [ebp - 0x{home:x}], xmm0')
   assert spill.address-start==0xe4
   assert block[-4].mnemonic=='call' and block[-4].address-start==0xec
 print('PASS four float arithmetic opcodes: original result spill follows destination argument evaluation')
 # Three comparison inputs are materialized as float values rather than
 # assignment lvalues, which restores the actual native SSE load order.
 ns=native_switch_entries[0x47];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x47][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 for block,start in ((list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns)),ns),
                     (list(detail_cs.disasm(body[cs:ce],cs)),cs)):
  for off,home in ((0x2b,0x5c8),(0xec,0x5d0),(0x1ef,0x5dc)):
   idx=next(i for i,x in enumerate(block) if x.address-start==off)
   assert block[idx].mnemonic=='movss' and block[idx].op_str.startswith('xmm0, dword ptr [ebp - ')
   # The maintained parent still has earlier shallow scalar homes displaced
   # by four bytes; the integrated native-type control resolves those homes.
   assert int(re.search(r'0x([0-9a-f]+)\]',block[idx].op_str)[1],16) in (home,home-4)
  idx=next(i for i,x in enumerate(block) if x.address-start==0x1f7)
  assert [x.mnemonic for x in block[idx:idx+6]]==['movss','divss','xorps','movss','divss','subss']
  assert block[idx+5].op_str=='xmm1, xmm2'
  assert block[idx+6].mnemonic=='comiss' and block[idx+6].op_str=='xmm0, xmm1'
 # Random radius difference must spill across the real signed-unit call,
 # after the singleton receiver is loaded, not as an earlier named result.
 ns=native_switch_entries[0x25];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x25][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 for block,start in ((list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns)),ns),
                     (list(detail_cs.disasm(body[cs:ce],cs)),cs)):
  seq=[x for x in block if 0xe1<=x.address-start<=0xf6]
  assert [x.mnemonic for x in seq]==['subss','mov','movss','call']
  assert seq[1].op_str.startswith('ecx, ') and seq[2].op_str=='dword ptr [ebp - 0x750], xmm0'
 print('PASS native directional comparison SSE load order and signed-radius call spill')






 # Motion-component selectors use helper fallthrough, then the same
 # original float stores and interpolation activation bit.
 for op in (0x61,0x62):
  ns=native_switch_entries[op];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert (ne-ns,len(nb),ce-cs,len(cb))==(145,28,144,28)
  assert [x.address-ns for x in nb if x.size==5 and x.bytes[0]==0xe8]==[x.address-cs for x in cb if x.size==5 and x.bytes[0]==0xe8]==[47]
  assert [(x.address-ns,x.mnemonic,int(x.op_str,0)-ns) for x in nb if x.mnemonic=='je']==[(x.address-cs,x.mnemonic,int(x.op_str,0)-cs) for x in cb if x.mnemonic=='je']==[(13,'je',60)]
 print('PASS motion opcodes 0x1A9/0x1AA: original helper-first float selectors and both local E8 offsets')
 # Remaining packed-flag setters preserve helper-first operand reads.
 # The bitfield stores still differ from native, independently of the selectors.
 for op,native_extent,candidate_extent,heads in (
     (0x6d,122,128,28),(0x5b,127,126,28),(0x40,236,246,54),
     (0x41,147,145,31),(0x42,124,123,28),(0x46,127,125,28)):
  ns=native_switch_entries[op];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[op][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert (ne-ns,len(nb),ce-cs,len(cb))==(native_extent,heads,candidate_extent,heads)
  nsites=[x.address-ns for x in nb if x.size==5 and x.bytes[0]==0xe8]
  csites=[x.address-cs for x in cb if x.size==5 and x.bytes[0]==0xe8]
  assert nsites==([40,154] if op==0x40 else [40])
  assert csites==([40,159] if op==0x40 else [40])
  assert [x.mnemonic for x in nb if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==[x.mnemonic for x in cb if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==['je']*(2 if op==0x40 else 1)
 print('PASS six remaining packed-flag selectors: seven native JE branches and six local E8 sites; second 0x138 call is five bytes late')

 # Mode setter consumes the low byte of a four-byte script operand and
 # clears the actual 4..5 bitfield in the adjacent mode byte.
 ns=native_switch_entries[0x36];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x36][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert (ne-ns,len(nb),ce-cs,len(cb))==(62,12,61,12)
 for block in (nb,cb):
  assert block[0].mnemonic=='mov' and block[0].op_str.endswith(', 4')
  assert block[1].mnemonic=='imul' and block[1].op_str.endswith(', 0')
  assert any(x.mnemonic=='and' and x.op_str.endswith(', 0xcf') and x.op_str.split(',')[0] in ('al','cl','dl') for x in block)
  assert not any(x.mnemonic=='movzx' for x in block)
 print('PASS script opcode 0x12E: original word stride and byte bitfield clear; 61B/12 heads versus native 62B/12 heads')


 # Geometry allocation uses two real vertices per element. Match both
 # the helper-first selector and the native multiply-stride/shift sequence.
 for opcode,stride,extent,heads,call_sites in (
     (0x7D,0x1c,117,27,[53,106]),(0x7E,0x1c,117,27,[53,106]),
     (0x7F,0x1c,117,27,[53,106]),(0x86,0x18,117,27,[53,106]),
     (0x87,0x18,117,27,[53,106]),(0x9E,0x1c,211,47,[53,106,151])):
  ns=native_switch_entries[opcode];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[opcode][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert (ne-ns,len(nb),ce-cs,len(cb))==(extent,heads,extent,heads)
  assert [x.address-ns for x in nb if x.size==5 and x.bytes[0]==0xE8]==[x.address-cs for x in cb if x.size==5 and x.bytes[0]==0xE8]==call_sites
  for block in (nb,cb):
   assert any(x.mnemonic=='imul' and x.op_str.endswith(f', 0x{stride:x}') and block[i+1].mnemonic=='shl' and block[i+1].op_str.endswith(', 1') for i,x in enumerate(block[:-1]))
 print('PASS six geometry allocation opcodes: typed paired-vertex stride, native branch polarity and all 13 local E8 offsets')
 # The flip field is a true two-bit byte field; compare register forms,
 # local branch topology and the relocation-bearing multiplier loads.
 for opcode,extent,heads in ((0x3c,120,25),(0x3d,121,25),(0x70,170,35)):
  ns=native_switch_entries[opcode];ne=min(x for x in native_switch_entries if x>ns)
  cs=int(candidate_label_entries[opcode][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
  nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
  cb=list(detail_cs.disasm(body[cs:ce],cs))
  assert (ne-ns,len(nb),ce-cs,len(cb))==(extent,heads,extent,heads)
  def flip_form(x,start):
   if x.mnemonic=='jmp' and not start<=int(x.op_str,0)<start+extent:
    return (x.mnemonic,x.size,'exit')
   if x.mnemonic.startswith('j'):
    return (x.mnemonic,x.size,int(x.op_str,0)-start)
   op=re.sub(r'\[ebp\s*[-+]\s*0x[0-9a-fA-F]+\]','[ebp-SLOT]',x.op_str)
   if x.mnemonic=='mulss':
    op=re.sub(r'dword ptr \[(0x56e0f4|0)\]','dword ptr [NEGATIVE_ONE]',op)
   return (x.mnemonic,x.size,op)
  assert [flip_form(x,ns) for x in nb]==[flip_form(x,cs) for x in cb],hex(opcode)
 print('PASS three mirror flip opcodes: native bitfield register forms, block lengths, conditional destinations and negative-one loads')
 native_case71_start=native_switch_entries[0x71]
 native_case71_end=min(x for x in native_switch_entries if x>native_case71_start)
 native_case71_body=pe.raw_at(image,base,sections,native_case71_start,native_case71_end-native_case71_start)
 native_case71_calls=[x.address-native_case71_start for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case71_body,native_case71_start) if x.size==5 and x.bytes[0]==0xE8]
 candidate_case71_start=int(candidate_label_entries[0x71][1]['section_delta'])
 candidate_case71_end=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>candidate_case71_start)
 candidate_case71_calls=[x.address-candidate_case71_start for x in calls if candidate_case71_start<=x.address<candidate_case71_end]
 assert native_case71_calls==candidate_case71_calls==[0x2e,0x85,0xdd,0x136],(native_case71_calls,candidate_case71_calls)
 native_case4_start=native_switch_entries[4]
 native_case4_end=min(x for x in native_switch_entries if x>native_case4_start)
 native_case4_body=pe.raw_at(image,base,sections,native_case4_start,native_case4_end-native_case4_start)
 native_case4_calls=[x.address-native_case4_start for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case4_body,native_case4_start) if x.size==5 and x.bytes[0]==0xE8]
 candidate_case4_start=int(candidate_label_entries[4][1]['section_delta'])
 candidate_case4_end=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>candidate_case4_start)
 candidate_case4_calls=[x.address-candidate_case4_start for x in calls if candidate_case4_start<=x.address<candidate_case4_end]
 assert native_case4_calls==candidate_case4_calls==[0x3a,0x77],(native_case4_calls,candidate_case4_calls)
 native_case6_start=native_switch_entries[6]
 native_case6_end=min(x for x in native_switch_entries if x>native_case6_start)
 native_case6_body=pe.raw_at(image,base,sections,native_case6_start,native_case6_end-native_case6_start)
 native_case6_calls=[x.address-native_case6_start for x in Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case6_body,native_case6_start) if x.size==5 and x.bytes[0]==0xE8]
 candidate_case6_start=int(candidate_label_entries[6][1]['section_delta'])
 candidate_case6_end=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>candidate_case6_start)
 candidate_case6_calls=[x.address-candidate_case6_start for x in calls if candidate_case6_start<=x.address<candidate_case6_end]
 assert native_case6_calls==candidate_case6_calls==[0x28,0x73],(native_case6_calls,candidate_case6_calls)
 # Opcode 0x64's two zero tangent temporaries are real float objects. Their
 # natural type selects MSVC's original XORPS/MOVSS zero-store sequence.
 native_case100_start=native_switch_entries[0x64]
 native_case100_end=min(x for x in native_switch_entries if x>native_case100_start)
 candidate_case100_start=int(candidate_label_entries[0x64][1]['section_delta'])
 candidate_case100_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case100_start)
 native_case100_body=pe.raw_at(image,base,sections,native_case100_start,
                              native_case100_end-native_case100_start)
 candidate_case100_body=body[candidate_case100_start:candidate_case100_end]
 native_case100_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case100_body,native_case100_start))
 candidate_case100_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case100_body,candidate_case100_start))
 native_case100_calls=[x for x in native_case100_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case100_calls=[x for x in candidate_case100_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case100_body),len(native_case100_ins),len(native_case100_calls))==(461,99,9)
 assert (len(candidate_case100_body),len(candidate_case100_ins),len(candidate_case100_calls))==(460,99,9)
 native_case100_call_nops=sum(1 for i,x in enumerate(native_case100_ins[:-1])
                               if x.size==5 and x.bytes[0]==0xE8 and native_case100_ins[i+1].mnemonic=='nop')
 candidate_case100_call_nops=sum(1 for i,x in enumerate(candidate_case100_ins[:-1])
                                  if x.size==5 and x.bytes[0]==0xE8 and candidate_case100_ins[i+1].mnemonic=='nop')
 assert native_case100_call_nops==candidate_case100_call_nops==6,(native_case100_call_nops,candidate_case100_call_nops)
 assert sum(x.mnemonic=='xorps' for x in native_case100_ins)==2
 assert sum(x.mnemonic=='xorps' for x in candidate_case100_ins)==2
 assert sum(x.mnemonic=='movss' and '[ebp -' in x.op_str and x.op_str.endswith(', xmm0')
            for x in candidate_case100_ins)>=2
 # The condition opcode 0x33 has a real false/skip target after the shared
 # comparison. Preserve the compare block instead of letting switch-break
 # fall through into the true/shared path and optimizing the comparison away.
 native_case33_start=native_switch_entries[0x33]
 native_case33_end=min((x for x in native_switch_entries if x>native_case33_start),
                       default=0x00434FFE)
 candidate_case33_start=int(candidate_label_entries[0x33][1]['section_delta'])
 candidate_case33_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case33_start),
                          default=CANDIDATE_CODE_SIZE)
 native_case33_body=pe.raw_at(image,base,sections,native_case33_start,
                              native_case33_end-native_case33_start)
 candidate_case33_body=body[candidate_case33_start:candidate_case33_end]
 native_case33_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case33_body,native_case33_start))
 candidate_case33_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case33_body,candidate_case33_start))
 native_case33_calls=[x for x in native_case33_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case33_calls=[x for x in candidate_case33_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case33_body),len(native_case33_ins),len(native_case33_calls))==(859,200,17)
 assert (len(candidate_case33_body),len(candidate_case33_ins),len(candidate_case33_calls))==(862,201,17)
 assert sum(x.mnemonic=='comiss' for x in native_case33_ins)==1
 assert sum(x.mnemonic=='comiss' for x in candidate_case33_ins)==1
 assert sum(x.mnemonic=='jb' for x in native_case33_ins)>=1
 assert sum(x.mnemonic=='jb' for x in candidate_case33_ins)>=1
 assert [x.address-native_case33_start for x in native_case33_calls]==[x.address-candidate_case33_start for x in candidate_case33_calls]==[47,135,230,325,380,423,438,478,521,562,605,738,749,780,805,833,850]
 # The raw native code ends at RET. MSVC emits one natural alignment NOP
 # before the compiler's switch data in this candidate section.
 assert native_case33_ins[-1].mnemonic=='ret'
 assert candidate_case33_ins[-2].mnemonic=='ret' and candidate_case33_ins[-1].mnemonic=='nop'
 # Both corner projection paths use corner 1 for X and corner 2 for Y.
 # Verify the 8-byte Vector2 index shift and actual Y member in the native
 # and compiler-emitted streams, and preserve the real Graphics relocation.
 def projected_height(block):
  for i,x in enumerate(block):
   if x.mnemonic=='movss' and re.search(r'\[e[a-z]{2} \+ 0x39c\]',x.op_str):
    region=block[max(0,i-10):i+1]
    return (any(y.mnemonic=='shl' and y.op_str.endswith(', 1') for y in region)
            and any(y.mnemonic=='subss' and '+ 0x37c]' in y.op_str for y in region))
  return False
 ns=native_switch_entries[0x5a];ne=min(x for x in native_switch_entries if x>ns)
 cs=int(candidate_label_entries[0x5a][1]['section_delta']);ce=min(int(x['section_delta']) for _,x in candidate_label_entries if int(x['section_delta'])>cs)
 nb=list(detail_cs.disasm(pe.raw_at(image,base,sections,ns,ne-ns),ns))
 cb=list(detail_cs.disasm(body[cs:ce],cs))
 assert (ne-ns,len(nb),ce-cs,len(cb))==(327,75,327,75)
 assert all(projected_height(block) for block in (nb,cb,native_case33_ins,candidate_case33_ins))
 graphics_rows=[x for x in relocations if x['type']=='DIR32' and x['symbol']=='?process_graphics@th20@@3UGraphics@1@A']
 assert len(graphics_rows)==1 and int(graphics_rows[0]['addend'])==0x278+0x144
 native_graphics=0x5c4d40
 assert native_graphics+0x278+0x144+3*0x16c==0x5c5540
 assert any(x.mnemonic=='add' and x.op_str.endswith(', 0x5c50fc') for x in native_case33_ins)
 assert any(x.mnemonic=='imul' and x.op_str.endswith(', 3') for x in candidate_case33_ins)
 print('PASS both projected rectangle heights and typed viewport final-vector owner; all 17 comparison/epilogue E8 offsets match native')

 # Opcode 0x54 materializes the owner pointer to vector_50 as a real local,
 # matching the native stack-spill/reload lifetime rather than recomputing the
 # member address at the final helper call.
 native_case54_start=native_switch_entries[0x54]
 native_case54_end=min((x for x in native_switch_entries if x>native_case54_start),
                       default=0x00434FFE)
 candidate_case54_start=int(candidate_label_entries[0x54][1]['section_delta'])
 candidate_case54_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case54_start),
                          default=CANDIDATE_CODE_SIZE)
 native_case54_body=pe.raw_at(image,base,sections,native_case54_start,
                              native_case54_end-native_case54_start)
 candidate_case54_body=body[candidate_case54_start:candidate_case54_end]
 native_case54_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case54_body,native_case54_start))
 candidate_case54_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case54_body,candidate_case54_start))
 native_case54_calls=[x for x in native_case54_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case54_calls=[x for x in candidate_case54_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case54_body),len(native_case54_ins),len(native_case54_calls))==(402,89,5)
 assert (len(candidate_case54_body),len(candidate_case54_ins),len(candidate_case54_calls))==(402,89,5)
 # The 0x66 and 0x6B helpers have the same native owner-pointer spill/reload
 # shape, for vector_68 and vector_58 respectively.
 for dispatch_case in (0x66,0x6B):
  native_start=native_switch_entries[dispatch_case]
  native_end=min((x for x in native_switch_entries if x>native_start),default=0x00434FFE)
  candidate_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  candidate_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                     if int(x['section_delta'])>candidate_start),default=CANDIDATE_CODE_SIZE)
  native_block=pe.raw_at(image,base,sections,native_start,native_end-native_start)
  candidate_block=body[candidate_start:candidate_end]
  native_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_block,native_start))
  candidate_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_block,candidate_start))
  native_block_calls=[x for x in native_block_ins if x.size==5 and x.bytes[0]==0xE8]
  candidate_block_calls=[x for x in candidate_block_ins if x.size==5 and x.bytes[0]==0xE8]
  assert (len(native_block),len(native_block_ins),len(native_block_calls))==(402,89,5)
  assert (len(candidate_block),len(candidate_block_ins),len(candidate_block_calls))==(402,89,5)
 # List-initialized const-reference arguments restore the native unnamed
 # temporary homes while retaining the explicit re-address after construction.
 case4f=text[text.index('case 0x197: {'):text.index('case 0x1b1: {')]
 assert case4f.index('auto* local_duration_owner = &base.interpolation_8c;') < case4f.index('if ((instruction->operand_flags & 1U) != 0)')
 assert 'local_duration_owner->set_duration(local_1ec);' in case4f
 for name in ('local_tangent_start_owner','local_tangent_end_owner','local_mode_owner','local_start_owner','local_start_owner_alt'):
  assert name in case4f

 assert 'base.interpolation_8c.set_end({' in case4f
 case52=text[text.index('case 0x19a: {'):text.index('case 0x19b: {')]
 assert 'base.interpolation_160.set_end({' in case52
 for dispatch_case, native_extent, native_heads, native_call_count, candidate_extent, candidate_heads in (
     (0x4F,707,153,13,708,153), (0x52,668,141,12,667,141)):
  native_start=native_switch_entries[dispatch_case]
  native_end=min((x for x in native_switch_entries if x>native_start),default=0x00434FFE)
  candidate_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  candidate_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                     if int(x['section_delta'])>candidate_start),default=CANDIDATE_CODE_SIZE)
  native_block=pe.raw_at(image,base,sections,native_start,native_end-native_start)
  candidate_block=body[candidate_start:candidate_end]
  native_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_block,native_start))
  candidate_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_block,candidate_start))
  native_block_calls=[x for x in native_block_ins if x.size==5 and x.bytes[0]==0xE8]
  candidate_block_calls=[x for x in candidate_block_ins if x.size==5 and x.bytes[0]==0xE8]
  assert (len(native_block),len(native_block_ins),len(native_block_calls))==(native_extent,native_heads,native_call_count),(dispatch_case,'native',len(native_block),len(native_block_ins),len(native_block_calls))
  assert (len(candidate_block),len(candidate_block_ins),len(candidate_block_calls))==(candidate_extent,candidate_heads,native_call_count),(dispatch_case,'candidate',len(candidate_block),len(candidate_block_ins),len(candidate_block_calls),'expected',candidate_extent,candidate_heads,native_call_count)
 # The native 0x77 block keeps separate parent and resolved-child pointers:
 # the parent crosses spawn_child, then the child owns both coordinate writes.
 # Pin the distinct lifetimes and all six call offsets independently.
 case77=text[text.index('case 0x1f9: {'):text.index('case 0x1fe: {')]
 assert 'previous_file_437470()->spawn_child(' in case77
 assert 'Animation* local_564 = local_handle.resolve();' in case77
 assert 'this, (base.flags.word_04 >> 0x12 & 1) != 0 ? 4 : 0' in case77
 assert case77.index('local_handle.resolve()') < case77.index('local_564->base.vector_484.x =') < case77.index('local_564->base.vector_484.y =')
 assert 'reinterpret_cast<volatile float*>' not in case77
 for mask in ('1U','2U','4U'):
  assert f'(instruction->operand_flags & {mask}) != 0' in case77
 native_case77_start=native_switch_entries[0x77]
 native_case77_end=min(x for x in native_switch_entries if x>native_case77_start)
 candidate_case77_start=int(candidate_label_entries[0x77][1]['section_delta'])
 candidate_case77_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                          if int(x['section_delta'])>candidate_case77_start)
 native_case77_ins=list(detail_cs.disasm(pe.raw_at(image,base,sections,native_case77_start,
                                                    native_case77_end-native_case77_start),native_case77_start))
 candidate_case77_ins=list(detail_cs.disasm(body[candidate_case77_start:candidate_case77_end],candidate_case77_start))
 assert (len(native_case77_ins),len(candidate_case77_ins))==(89,89)
 native_case77_calls=[x.address-native_case77_start for x in native_case77_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case77_calls=[x.address-candidate_case77_start for x in candidate_case77_ins if x.size==5 and x.bytes[0]==0xE8]
 assert native_case77_calls==[6,111,179,187,245,354],native_case77_calls
 assert candidate_case77_calls==[6,111,179,187,245,354],candidate_case77_calls
 native_case77_jcc=[x.mnemonic for x in native_case77_ins if x.mnemonic.startswith('j') and x.mnemonic!='jmp']
 candidate_case77_jcc=[x.mnemonic for x in candidate_case77_ins if x.mnemonic.startswith('j') and x.mnemonic!='jmp']
 assert native_case77_jcc==candidate_case77_jcc==['je','je','je','je']
 case7c=text[text.index('case 0x1fe: {'):text.index('case 0x1f6: {')]
 assert 'previous_file_437470()->spawn_child(' in case7c
 assert 'this, (base.flags.word_04 >> 0x12 & 1) != 0 ? 6 : 2' in case7c
 assert 'Animation* local_f4 = local_handle.resolve();' in case7c
 assert case7c.index('local_handle.resolve()') < case7c.index('local_f4->base.vector_484.x =') < case7c.index('local_f4->base.vector_484.y =')
 assert '(instruction->operand_flags & 2U) != 0' in case7c
 assert '(instruction->operand_flags & 4U) != 0' in case7c
 native_case7c_start=native_switch_entries[0x7c]
 native_case7c_end=min(x for x in native_switch_entries if x>native_case7c_start)
 candidate_case7c_start=int(candidate_label_entries[0x7c][1]['section_delta'])
 candidate_case7c_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                          if int(x['section_delta'])>candidate_case7c_start)
 native_case7c_ins=list(detail_cs.disasm(pe.raw_at(image,base,sections,native_case7c_start,
                                                    native_case7c_end-native_case7c_start),native_case7c_start))
 candidate_case7c_ins=list(detail_cs.disasm(body[candidate_case7c_start:candidate_case7c_end],candidate_case7c_start))
 assert (len(native_case7c_ins),len(candidate_case7c_ins))==(89,89)
 native_case7c_calls=[x.address-native_case7c_start for x in native_case7c_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case7c_calls=[x.address-candidate_case7c_start for x in candidate_case7c_ins if x.size==5 and x.bytes[0]==0xE8]
 assert native_case7c_calls==candidate_case7c_calls==[6,111,179,187,245,354],(native_case7c_calls,candidate_case7c_calls)
 for dispatch_case, native_extent, native_heads, native_call_count, candidate_extent, candidate_heads in (
     (0x72,146,34,3,146,34), (0x73,146,34,3,146,34),
     (0x74,146,34,3,146,34), (0x75,146,34,3,146,34),
     (0x24,327,75,5,327,75), (0x50,452,108,7,452,108),
     (0x53,513,114,13,512,114), (0x55,452,108,7,452,108),
     (0x9E,211,47,3,211,47), (0x9F,141,28,2,141,28),
     (0x25,463,94,8,463,94),
     (0x76,146,34,3,146,34),
     (0x77,421,89,6,421,89),
     (0x69,630,136,13,630,136), (0x78,444,97,8,444,97),
     (0x7A,150,36,3,150,36), (0x7C,421,89,6,421,89),
     (0x52,668,141,12,667,141), (99,461,99,9,460,99),
     (0x64,461,99,9,460,99)):
  native_start=native_switch_entries[dispatch_case]
  native_end=min((x for x in native_switch_entries if x>native_start),default=0x00434FFE)
  candidate_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  candidate_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                     if int(x['section_delta'])>candidate_start),default=CANDIDATE_CODE_SIZE)
  native_block=pe.raw_at(image,base,sections,native_start,native_end-native_start)
  candidate_block=body[candidate_start:candidate_end]
  native_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_block,native_start))
  candidate_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_block,candidate_start))
  native_block_calls=[x for x in native_block_ins if x.size==5 and x.bytes[0]==0xE8]
  candidate_block_calls=[x for x in candidate_block_ins if x.size==5 and x.bytes[0]==0xE8]
  assert (len(native_block),len(native_block_ins),len(native_block_calls))==(native_extent,native_heads,native_call_count)
  assert (len(candidate_block),len(candidate_block_ins),len(candidate_block_calls))==(candidate_extent,candidate_heads,native_call_count),(dispatch_case,len(candidate_block),len(candidate_block_ins),len(candidate_block_calls),candidate_extent,candidate_heads,native_call_count)
  if dispatch_case==0x53:
   assert [x.mnemonic for x in native_block_ins if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==[x.mnemonic for x in candidate_block_ins if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==['je','je']
   native_angle_calls=[x.address-native_start for x in native_block_calls]
   candidate_angle_calls=[x.address-candidate_start for x in candidate_block_calls]
   assert native_angle_calls==[58,108,147,159,198,210,258,305,317,386,446,458,476]
   assert candidate_angle_calls==[57,107,145,157,196,208,257,303,315,385,445,457,475]
   assert sum(abs(a-b) for a,b in zip(native_angle_calls,candidate_angle_calls))==19
  if dispatch_case==0x69:
   native_interpolation_calls=[x.address-native_start for x in native_block_calls]
   candidate_interpolation_calls=[x.address-candidate_start for x in candidate_block_calls]
   assert native_interpolation_calls==[58,108,142,176,223,282,326,338,390,477,552,602,619]
   assert candidate_interpolation_calls==[57,107,140,174,222,282,327,339,391,478,553,602,619]
   assert sum(abs(a-b) for a,b in zip(native_interpolation_calls,candidate_interpolation_calls))==12
 # Opcodes 0x54/0x6B/0x66 each end with a native helper call followed by
 # one NOP. Real local scopes restore those exact final call ordinals.
 for dispatch_case in (0x54,0x6B,0x66):
  native_start=native_switch_entries[dispatch_case]
  native_end=min(x for x in native_switch_entries if x>native_start)
  candidate_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  candidate_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                    if int(x['section_delta'])>candidate_start)
  native_block=pe.raw_at(image,base,sections,native_start,native_end-native_start)
  candidate_block=body[candidate_start:candidate_end]
  native_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_block,native_start))
  candidate_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_block,candidate_start))
  native_block_call_indices=[i for i,x in enumerate(native_ins) if x.size==5 and x.bytes[0]==0xE8]
  candidate_block_call_indices=[i for i,x in enumerate(candidate_ins) if x.size==5 and x.bytes[0]==0xE8]
  native_nops={ordinal for ordinal,index in enumerate(native_block_call_indices)
               if index+1<len(native_ins) and native_ins[index+1].mnemonic=='nop'}
  candidate_nops={ordinal for ordinal,index in enumerate(candidate_block_call_indices)
                  if index+1<len(candidate_ins) and candidate_ins[index+1].mnemonic=='nop'}
  assert native_nops==candidate_nops=={4},(dispatch_case,native_nops,candidate_nops)
  native_branch_profile={name:sum(x.mnemonic==name for x in native_ins) for name in ('je','jne','jmp')}
  candidate_branch_profile={name:sum(x.mnemonic==name for x in candidate_ins) for name in ('je','jne','jmp')}
  assert native_branch_profile==candidate_branch_profile,(dispatch_case,native_branch_profile,candidate_branch_profile)
 # Opcode 0x5C has ten independent flagged-operand selectors. Native MSVC
 # keeps each conversion helper on the fallthrough path and JE-skips to the
 # raw operand; pin that polarity and the whole owned block's branch profile.
 case5c=text[text.index('case 0x1a4: {'):text.index('case 0x198: {')]
 assert 'local_90.x = (instruction->operand_flags & 2U) != 0' in case5c
 assert '? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1])' in case5c
 assert ': (reinterpret_cast<float*>(&instruction->first_operand)[1]);' in case5c
 for mask,local,helper in (
     ('4U','local_20c','float_value'), ('8U','local_210','float_value'),
     ('0x80U','local_214','float_value'), ('0x100U','local_218','float_value'),
     ('0x200U','local_21c','float_value')):
  assert f'if ((instruction->operand_flags & {mask}) != 0) {{' in case5c
  assert case5c.index(f'if ((instruction->operand_flags & {mask}) != 0) {{') < case5c.index(f'{local} = this->{helper}(')
 assert 'base.interpolation_8c.set_duration(\n            (instruction->operand_flags & 1U) != 0' in case5c
 assert 'base.interpolation_8c.set_end({' in case5c
 for block,operand_masks,indices in ((case4f,('4U','8U','0x10U'),(2,3,4)),
                                    (case52,('4U','8U','0x10U'),(2,3,4)),
                                    (case5c,('0x10U','0x20U','0x40U'),(4,5,6))):
  expr=block[block.index('.set_end({'):]
  last=-1
  for mask,index in zip(operand_masks,indices):
   start=expr.index(f'(instruction->operand_flags & {mask}) != 0')
   assert start>last
   assert f'this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[{index}])' in expr[start:]
   last=start
 native_case5c_start=native_switch_entries[0x5C]
 native_case5c_end=min(x for x in native_switch_entries if x>native_case5c_start)
 candidate_case5c_start=int(candidate_label_entries[0x5C][1]['section_delta'])
 candidate_case5c_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case5c_start),default=CANDIDATE_CODE_SIZE)
 native_case5c_body=pe.raw_at(image,base,sections,native_case5c_start,native_case5c_end-native_case5c_start)
 candidate_case5c_body=body[candidate_case5c_start:candidate_case5c_end]
 native_case5c_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case5c_body,native_case5c_start))
 candidate_case5c_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case5c_body,candidate_case5c_start))
 native_case5c_calls=[x for x in native_case5c_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case5c_calls=[x for x in candidate_case5c_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case5c_body),len(native_case5c_ins),len(native_case5c_calls))==(1348,281,21)
 assert (len(candidate_case5c_body),len(candidate_case5c_ins),len(candidate_case5c_calls))==(1349,281,21)
 native_case5c_branches={name:sum(x.mnemonic==name for x in native_case5c_ins) for name in ('je','jne','jmp')}
 candidate_case5c_branches={name:sum(x.mnemonic==name for x in candidate_case5c_ins) for name in ('je','jne','jmp')}
 assert native_case5c_branches==candidate_case5c_branches=={'je':10,'jne':1,'jmp':12}
 native_case5c_call_ordinals=[i for i,x in enumerate(native_case5c_ins)
                                  if x.size==5 and x.bytes[0]==0xE8]
 candidate_case5c_call_ordinals=[i for i,x in enumerate(candidate_case5c_ins)
                                     if x.size==5 and x.bytes[0]==0xE8]
 native_case5c_nop_calls={ordinal for ordinal,index in enumerate(native_case5c_call_ordinals)
                          if index+1<len(native_case5c_ins) and native_case5c_ins[index+1].mnemonic=='nop'}
 candidate_case5c_nop_calls={ordinal for ordinal,index in enumerate(candidate_case5c_call_ordinals)
                             if index+1<len(candidate_case5c_ins) and candidate_case5c_ins[index+1].mnemonic=='nop'}
 assert native_case5c_nop_calls==candidate_case5c_nop_calls and len(native_case5c_nop_calls)==5,(
     native_case5c_nop_calls,candidate_case5c_nop_calls)
 # Opcode 0x4F has three native call-boundary NOPs, including the end
 # Vector3 setter. The local object's constructor and setter share one scope.
 native_case4f_start=native_switch_entries[0x4F]
 native_case4f_end=min(x for x in native_switch_entries if x>native_case4f_start)
 candidate_case4f_start=int(candidate_label_entries[0x4F][1]['section_delta'])
 candidate_case4f_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case4f_start)
 native_case4f_body=pe.raw_at(image,base,sections,native_case4f_start,native_case4f_end-native_case4f_start)
 candidate_case4f_body=body[candidate_case4f_start:candidate_case4f_end]
 native_case4f_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case4f_body,native_case4f_start))
 candidate_case4f_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case4f_body,candidate_case4f_start))
 native_case4f_calls=[x for x in native_case4f_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case4f_calls=[x for x in candidate_case4f_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case4f_body),len(native_case4f_ins),len(native_case4f_calls))==(707,153,13)
 assert (len(candidate_case4f_body),len(candidate_case4f_ins),len(candidate_case4f_calls))==(708,153,13)
 native_case4f_call_nops=sum(1 for i,x in enumerate(native_case4f_ins[:-1])
                              if x.size==5 and x.bytes[0]==0xE8 and native_case4f_ins[i+1].mnemonic=='nop')
 candidate_case4f_call_nops=sum(1 for i,x in enumerate(candidate_case4f_ins[:-1])
                                 if x.size==5 and x.bytes[0]==0xE8 and candidate_case4f_ins[i+1].mnemonic=='nop')
 assert native_case4f_call_nops==candidate_case4f_call_nops==5,(native_case4f_call_nops,candidate_case4f_call_nops)
 assert [x.mnemonic for x in native_case4f_ins if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==[x.mnemonic for x in candidate_case4f_ins if x.mnemonic.startswith('j') and x.mnemonic!='jmp']==['je','jne','je','je','je']
 assert [x.address-native_case4f_start for x in native_case4f_calls]==[57,107,140,174,222,282,327,396,483,571,660,678,696]
 assert [x.address-candidate_case4f_start for x in candidate_case4f_calls]==[58,108,142,175,223,283,327,397,484,572,661,679,697]
 print('PASS opcode 0x4F: seven distinct receiver homes, native helper-first selectors, all 13 local E8 offsets within two bytes')

 # Opcode 0x52 has two native call-boundary NOPs: after the start Motion
 # setter and after the end setter. Both now arise from real C++ scopes.
 native_case52_start=native_switch_entries[0x52]
 native_case52_end=min(x for x in native_switch_entries if x>native_case52_start)
 candidate_case52_start=int(candidate_label_entries[0x52][1]['section_delta'])
 candidate_case52_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case52_start)
 native_case52_body=pe.raw_at(image,base,sections,native_case52_start,native_case52_end-native_case52_start)
 candidate_case52_body=body[candidate_case52_start:candidate_case52_end]
 native_case52_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case52_body,native_case52_start))
 candidate_case52_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case52_body,candidate_case52_start))
 native_case52_calls=[x for x in native_case52_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case52_calls=[x for x in candidate_case52_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case52_body),len(native_case52_ins),len(native_case52_calls))==(668,141,12)
 assert (len(candidate_case52_body),len(candidate_case52_ins),len(candidate_case52_calls))==(667,141,12)
 native_case52_call_nops=sum(1 for i,x in enumerate(native_case52_ins[:-1])
                              if x.size==5 and x.bytes[0]==0xE8 and native_case52_ins[i+1].mnemonic=='nop')
 candidate_case52_call_nops=sum(1 for i,x in enumerate(candidate_case52_ins[:-1])
                                 if x.size==5 and x.bytes[0]==0xE8 and candidate_case52_ins[i+1].mnemonic=='nop')
 assert native_case52_call_nops==candidate_case52_call_nops==2,(native_case52_call_nops,candidate_case52_call_nops)
 # Native receiver address is materialized before the integer operand
 # conversion, not after it. Pin both revised local call profiles.
 assert [x.address-native_case52_start for x in native_case52_calls]==[58,108,142,176,223,262,331,418,506,595,613,631]
 assert [x.address-candidate_case52_start for x in candidate_case52_calls]==[57,107,140,174,222,260,330,417,505,594,612,630]
 assert [x.address-native_case5c_start for x in native_case5c_calls]==[6,17,69,172,275,381,488,595,709,759,794,830,861,921,965,1036,1124,1212,1301,1319,1337]
 assert [x.address-candidate_case5c_start for x in candidate_case5c_calls]==[6,17,69,172,275,382,489,596,711,761,797,833,863,922,966,1037,1125,1213,1302,1320,1338]
 assert native_case52_ins[1].mnemonic==candidate_case52_ins[1].mnemonic=='add'
 assert native_case52_ins[1].op_str.endswith(', 0x160') and candidate_case52_ins[1].op_str.endswith(', 0x160')
 print('PASS 0x19A/0x1A4 duration receiver-before-operand order and all three braced end reference arguments')
 # Opcode 0x63 uses five genuine setter-call scopes. MSVC emits the five
 # original post-call NOPs naturally; reset_timer contributes the sixth.
 native_case63_start=native_switch_entries[99]
 native_case63_end=min(x for x in native_switch_entries if x>native_case63_start)
 candidate_case63_start=int(candidate_label_entries[99][1]['section_delta'])
 candidate_case63_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case63_start)
 native_case63_body=pe.raw_at(image,base,sections,native_case63_start,native_case63_end-native_case63_start)
 candidate_case63_body=body[candidate_case63_start:candidate_case63_end]
 native_case63_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case63_body,native_case63_start))
 candidate_case63_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case63_body,candidate_case63_start))
 native_case63_calls=[x for x in native_case63_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case63_calls=[x for x in candidate_case63_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case63_body),len(native_case63_ins),len(native_case63_calls))==(461,99,9)
 assert (len(candidate_case63_body),len(candidate_case63_ins),len(candidate_case63_calls))==(460,99,9)
 native_case63_call_nops=sum(1 for i,x in enumerate(native_case63_ins[:-1])
                              if x.size==5 and x.bytes[0]==0xE8 and native_case63_ins[i+1].mnemonic=='nop')
 candidate_case63_call_nops=sum(1 for i,x in enumerate(candidate_case63_ins[:-1])
                                 if x.size==5 and x.bytes[0]==0xE8 and candidate_case63_ins[i+1].mnemonic=='nop')
 assert native_case63_call_nops==candidate_case63_call_nops==6,(native_case63_call_nops,candidate_case63_call_nops)
 # Opcode 0x64 has six distinct native receiver-pointer lifetimes: duration,
 # both tangent zero stores, mode, start, and flagged end-value conversion.
 case64=text[text.index('case 0x1ac: {'):text.index('case 0x12e: {')]
 assert 'local_tangent_start_owner->set_tangent_start(0.0f);' in case64
 assert 'local_tangent_end_owner->set_tangent_end(0.0f);' in case64
 assert 'local_mode_owner->set_mode((&instruction->first_operand)[1]);' in case64
 assert 'local_start_owner->set_start(*&base.field_3a4);' in case64
 assert case64.index('auto* local_end_owner = &base.interpolation_34c;') < case64.index('local_end_owner->set_end(')
 assert 'local_end_owner->set_end((instruction->operand_flags & 4U) != 0' in case64
 assert 'float local_2a8;' not in case64
 assert 'local_708' not in case64 and 'local_6f8' not in case64 and 'local_6f0' not in case64
 native_case64_start=native_switch_entries[0x64]
 native_case64_end=min(x for x in native_switch_entries if x>native_case64_start)
 candidate_case64_start=int(candidate_label_entries[0x64][1]['section_delta'])
 candidate_case64_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                           if int(x['section_delta'])>candidate_case64_start),default=CANDIDATE_CODE_SIZE)
 native_case64_body=pe.raw_at(image,base,sections,native_case64_start,native_case64_end-native_case64_start)
 candidate_case64_body=body[candidate_case64_start:candidate_case64_end]
 native_case64_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_case64_body,native_case64_start))
 candidate_case64_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_case64_body,candidate_case64_start))
 native_case64_calls=[x for x in native_case64_ins if x.size==5 and x.bytes[0]==0xE8]
 candidate_case64_calls=[x for x in candidate_case64_ins if x.size==5 and x.bytes[0]==0xE8]
 assert (len(native_case64_body),len(native_case64_ins),len(native_case64_calls))==(461,99,9)
 assert (len(candidate_case64_body),len(candidate_case64_ins),len(candidate_case64_calls))==(460,99,9)
 assert sum(x.mnemonic=='xorps' for x in native_case64_ins)==2
 assert sum(x.mnemonic=='xorps' for x in candidate_case64_ins)==2
 # The arithmetic/read-modify-write opcode families (dispatch cases 8..27)
 # pass an explicitly indexed operand address to integer_argument/float_argument.
 # At /Od MSVC must retain the original index*4 IMUL and LEA, even for index 0.
 operand_index_case_counts=[]
 for dispatch_case in range(8,28):
  native_start=native_switch_entries[dispatch_case]
  native_end=min(x for x in native_switch_entries if x>native_start)
  candidate_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  candidate_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                    if int(x['section_delta'])>candidate_start)
  native_block=pe.raw_at(image,base,sections,native_start,native_end-native_start)
  candidate_block=body[candidate_start:candidate_end]
  native_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_block,native_start))
  candidate_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_block,candidate_start))
  native_block_calls=[x.address-native_start for x in native_block_ins if x.size==5 and x.bytes[0]==0xE8]
  candidate_block_calls=[x.address-candidate_start for x in candidate_block_ins if x.size==5 and x.bytes[0]==0xE8]
  native_imul=sum(x.mnemonic=='imul' for x in native_block_ins)
  candidate_imul=sum(x.mnemonic=='imul' for x in candidate_block_ins)
  assert len(native_block)==len(candidate_block),(dispatch_case,len(native_block),len(candidate_block))
  assert len(native_block_ins)==len(candidate_block_ins),(dispatch_case,len(native_block_ins),len(candidate_block_ins))
  assert native_block_calls==candidate_block_calls,(dispatch_case,native_block_calls,candidate_block_calls)
  assert native_imul==candidate_imul,(dispatch_case,native_imul,candidate_imul)
  operand_index_case_counts.append((len(candidate_block),len(candidate_block_ins),len(candidate_block_calls),candidate_imul))
 assert len(operand_index_case_counts)==20
 extra_operand_index_cases=(7,*range(28,36),39)
 extra_operand_index_case_counts=[]
 for dispatch_case in extra_operand_index_cases:
  native_start=native_switch_entries[dispatch_case]
  native_end=min(x for x in native_switch_entries if x>native_start)
  candidate_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  candidate_end=min(int(x['section_delta']) for _,x in candidate_label_entries
                    if int(x['section_delta'])>candidate_start)
  native_block=pe.raw_at(image,base,sections,native_start,native_end-native_start)
  candidate_block=body[candidate_start:candidate_end]
  native_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_block,native_start))
  candidate_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_block,candidate_start))
  native_block_calls=[x.address-native_start for x in native_block_ins if x.size==5 and x.bytes[0]==0xE8]
  candidate_block_calls=[x.address-candidate_start for x in candidate_block_ins if x.size==5 and x.bytes[0]==0xE8]
  native_imul=sum(x.mnemonic=='imul' for x in native_block_ins)
  candidate_imul=sum(x.mnemonic=='imul' for x in candidate_block_ins)
  assert len(native_block)==len(candidate_block),(dispatch_case,len(native_block),len(candidate_block))
  assert len(native_block_ins)==len(candidate_block_ins),(dispatch_case,len(native_block_ins),len(candidate_block_ins))
  assert native_block_calls==candidate_block_calls,(dispatch_case,native_block_calls,candidate_block_calls)
  assert native_imul==candidate_imul,(dispatch_case,native_imul,candidate_imul)
  extra_operand_index_case_counts.append((len(candidate_block),len(candidate_block_ins),len(candidate_block_calls),candidate_imul))
 assert len(extra_operand_index_case_counts)==10
 # The polar-output pair (dispatch cases 36/37) also uses indexed float_argument
 # pointers. Both blocks now match their native extents, heads, and call offsets;
 # case37's constructor-following compiler NOP is gone.
 polar_case_results={}
 for dispatch_case in (36,37):
  native_start=native_switch_entries[dispatch_case]
  native_end=min(x for x in native_switch_entries if x>native_start)
  candidate_start=int(candidate_label_entries[dispatch_case][1]['section_delta'])
  candidate_end=min((int(x['section_delta']) for _,x in candidate_label_entries
                     if int(x['section_delta'])>candidate_start),default=CANDIDATE_CODE_SIZE)
  native_block=pe.raw_at(image,base,sections,native_start,native_end-native_start)
  candidate_block=body[candidate_start:candidate_end]
  native_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(native_block,native_start))
  candidate_block_ins=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(candidate_block,candidate_start))
  native_block_calls=[x.address-native_start for x in native_block_ins if x.size==5 and x.bytes[0]==0xE8]
  candidate_block_calls=[x.address-candidate_start for x in candidate_block_ins if x.size==5 and x.bytes[0]==0xE8]
  if dispatch_case==36:
   assert len(native_block)==len(candidate_block)==327
   assert len(native_block_ins)==len(candidate_block_ins)==75
   assert native_block_calls==candidate_block_calls==[47,134,212,261,314]
  else:
   assert len(native_block)==len(candidate_block)==463
   assert len(native_block_ins)==len(candidate_block_ins)==94
   assert candidate_block_calls==native_block_calls
  polar_case_results[dispatch_case]=(len(candidate_block),len(candidate_block_ins),candidate_block_calls)
 matched_call_sites=sum(a==b for a,b in zip(native_calls,candidate_calls))
 call_offset_delta=sum(abs(a-b) for a,b in zip(native_calls,candidate_calls))
 native_call_instruction_indices=[i for i,x in enumerate(native_instruction_stream)
                                   if x.mnemonic.startswith('call')]
 candidate_call_instruction_indices=[i for i,x in enumerate(ins)
                                      if x.mnemonic.startswith('call')]
 native_call_nop_ordinals={ordinal for ordinal,index in enumerate(native_call_instruction_indices)
                           if index+1<len(native_instruction_stream) and native_instruction_stream[index+1].mnemonic=='nop'}
 candidate_call_nop_ordinals={ordinal for ordinal,index in enumerate(candidate_call_instruction_indices)
                              if index+1<len(ins) and ins[index+1].mnemonic=='nop'}
 assert native_call_nop_ordinals <= candidate_call_nop_ordinals,(
     'native call-boundary NOP missing',native_call_nop_ordinals-candidate_call_nop_ordinals)
 candidate_only_call_nops=candidate_call_nop_ordinals-native_call_nop_ordinals
 assert candidate_only_call_nops==set(),candidate_only_call_nops
 candidate_sequence=candidate_call_target_sequence(relocations)
 candidate_targets=collections.Counter(candidate_sequence)
 assert candidate_targets==original_targets,('call target multiset mismatch',original_targets-candidate_targets,candidate_targets-original_targets)
 matched_call_targets=sum(a==b for a,b in zip(ORIGINAL_CALL_TARGET_SEQUENCE,candidate_sequence))
 assert matched_call_targets==CANDIDATE_CALL_SEQUENCE_MATCHES,matched_call_targets
 assert candidate_sequence[53:69]==ORIGINAL_CALL_TARGET_SEQUENCE[53:69], "opcode 0x47 sixteen native calls changed order"
 assert candidate_sequence[130:155]==ORIGINAL_CALL_TARGET_SEQUENCE[130:155], "opcode 2/3 Timer and scan calls changed order"
 assert candidate_sequence[155:171]==ORIGINAL_CALL_TARGET_SEQUENCE[155:171], "opcode 0x69 Vector3/interpolation call order changed"
 assert candidate_sequence[189:196]==ORIGINAL_CALL_TARGET_SEQUENCE[189:196], "opcode 0x50 Color3/operand call order changed"
 assert candidate_sequence[199:206]==ORIGINAL_CALL_TARGET_SEQUENCE[199:206], "opcode 0x55 Color3/operand call order changed"
 assert candidate_sequence[236:239]==ORIGINAL_CALL_TARGET_SEQUENCE[236:239], "opcode 0x54 Vector2/operand call order changed"
 assert candidate_sequence[241:244]==ORIGINAL_CALL_TARGET_SEQUENCE[241:244], "opcode 0x6B Vector2/operand call order changed"
 assert candidate_sequence[246:249]==ORIGINAL_CALL_TARGET_SEQUENCE[246:249], "opcode 0x66 Vector2/operand call order changed"
 assert candidate_sequence==ORIGINAL_CALL_TARGET_SEQUENCE, 'the complete 505-call target sequence must remain in native order'
 assert matched_call_sites==CANDIDATE_PHYSICAL_CALL_SITE_MATCHES,matched_call_sites
 assert call_offset_delta==CANDIDATE_CALL_OFFSET_DELTA,call_offset_delta
 # These three real VM spawn paths have observable child-resolution/writeback
 # ordering. Pin their original target subsequences independently of the
 # broader parent call-target multiset.
 child_writeback=(0x00437470,0x00437D00,0x00451050,0x0044CED0,0x00437EB0,0x00437EB0)
 child_update_vector=(0x00437470,0x00437D00,0x004512B0,0x0044CED0,0x00437EB0,0x00437EB0,0x00422DD0,0x00437840)
 assert count_call_subsequence(ORIGINAL_CALL_TARGET_SEQUENCE,child_writeback)==2
 assert count_call_subsequence(candidate_sequence,child_writeback)==2
 assert count_call_subsequence(ORIGINAL_CALL_TARGET_SEQUENCE,child_update_vector)==1
 assert count_call_subsequence(candidate_sequence,child_update_vector)==1
 dir32_relocations=[x for x in relocations if x['type']=='DIR32']
 label_dir32=sum(str(x['symbol']).startswith('$LN') for x in dir32_relocations)
 external_dir32=collections.Counter(str(x['symbol']) for x in dir32_relocations
                                    if not str(x['symbol']).startswith('$LN'))
 assert len(dir32_relocations)==CANDIDATE_DIR32,len(dir32_relocations)
 assert label_dir32==CANDIDATE_LOCAL_LABEL_DIR32,label_dir32
 assert sum(external_dir32.values())==CANDIDATE_EXTERNAL_DIR32,external_dir32
 expected_owner_relocations={
  '?default_timer_clock@th20@@3UClockScalar@1@A':7,
  '?native_polygon_random_5ba4c4@th20@@3UGameRandom@1@A':6,
  '?current_game_controller@th20@@3PAVGameController@1@A':2,
  '?native_animation_zero_tangent@th20@@3UVector3@1@B':6,
  '?native_pi@th20@@3MB':8,
  '?native_four@th20@@3MB':6,
  '?native_negative_one@th20@@3MB':4,
  '?native_two@th20@@3MB':2,
  '__xmm@80000000800000008000000080000000':3,
  '?native_one@th20@@3MB':1,
  '?native_zero@th20@@3MB':1,
  '?process_graphics@th20@@3UGraphics@1@A':1,
 }
 assert all(external_dir32[symbol]==count for symbol,count in expected_owner_relocations.items()),external_dir32
 assert '?native_animation_opcode_dispatch_435284@th20@@3QBEB' not in external_dir32
 # Distinct native file-backed zero vectors are not interchangeable symbols.
 # Attest this object's contents and its six observed native tangent reads.
 tangent_va=0x0056E058
 assert pe.raw_at(image,base,sections,tangent_va,12)==bytes(12)
 assert pe.raw_at(image,base,sections,0x0056FC08,12)==bytes(12)
 native_tangent_sites=[x.address for x in native_instruction_stream if x.mnemonic=='push' and x.op_str==hex(tangent_va)]
 assert native_tangent_sites==[0x42e31c,0x42e33e,0x42e5e1,0x42e603,0x42f307,0x42f329]
 for site in native_tangent_sites:
  assert site+1 in set(pe.physical_highlow(image,base,sections))
  following=next(x for x in native_instruction_stream if x.address==site+11)
  assert following.mnemonic=='call'
  assert int(following.op_str,0) in (0x00439480,0x00438B20)
 assert '?native_zero_position@th20@@3UVector3@1@B' not in external_dir32
 print('PASS distinct native Animation zero tangent object: 12 bytes and six PE-relocated setter arguments')

 print(f'PASS source compile and opcode coverage: {len(cases)} explicit cases + default sentinel (native 0xA0 maps to 0x0042B8D3)')
 print('PASS dispatch cases 8..27: all 20 native block extents, instruction counts, E8 offsets and IMUL counts match')
 print('PASS dispatch cases 7, 28..35 and 39: all 10 native block extents, instruction counts, E8 offsets and IMUL counts match')
 print('PASS polar dispatch cases36/37: exact 327B/75-head and 463B/94-head blocks; case37 constructor NOP removed and all native float_argument call offsets match')
 print('PASS opcode 2/3 switch blocks: complete native/candidate case2 635B/129 heads and case3 27B/5 heads; normalized instruction forms and branch destinations match')
 print('PASS opcode 0x64: receiver-pointer lifetimes, direct prvalue const-reference binding and two float-zero SSE temporaries preserve all six native setter NOPs; 460B/99 heads/9 calls vs native 461B/99/9')
 print('PASS opcodes 0x54/0x6B/0x66: vector_50/vector_58/vector_68 reference arguments, helper-fallthrough selectors and real post-call scopes; all three 402B/89-head/5-call blocks exact with native call-boundary NOPs')
 print('PASS opcodes 0x4F/0x52: list-initialized Vector3 end temporaries; 0x4F is 708B/153/13 vs native 707B/153/13 and 0x52 is 667B/141/12 versus native 668B/141/12 with native helper-fallthrough branches')
 print('PASS opcodes 0x72-0x78/0x7A/0x7C: parent/child pointer lifetimes restored; 0x72-0x76 each 146B/34/3, 0x7A 150B/36/3, 0x78 exact; 0x77/0x7C natural nested child calls with native receiver spills both 421B/89/6 with native call offsets')
 print('PASS opcode 0x24: explicit float_argument pointer lifetimes preserve native call order; 327B/75 heads/5 calls, 73/75 normalized heads')
 print('PASS opcode 0x53: helper-first duration and Angle end arguments; both native JE branches match; 512B/114 heads/13 calls vs native 513B/114/13, local E8 distance 19B')
 print('PASS opcode 0x69: helper-first integer operand branch, seven interpolation owner-pointer lifetimes, ordered polar operands and late end-owner store; 630B/136 heads/13 calls match native, local E8 distance 12B')
 print('PASS opcode 0x50: conditional integer operands feed Color3 target construction in native MSVC argument order, byte selector store follows construction; 452B/108 heads/7 calls exact with no constructor-call NOP')
 print('PASS opcode 0x55: conditional integer operands feed Color3 target construction in native MSVC argument order, byte selector store follows construction; 452B/108 heads/7 calls exact with no constructor-call NOP')
 print('PASS opcode 0x9E: first integer conversion remains before geometry allocation; second conversion stores directly to variables.field_00, removing the allocation-call NOP; 211B/47 heads/3 calls match native')
 print('PASS opcode 0x9F: float conversion stores directly to variables.field_10 after fixed-size geometry allocation; 141B/28 heads/2 calls exact with no allocation-call NOP')
 print('PASS opcode 0x25: both radius operands use direct conditional expressions after Vector3 construction; 463B/94 heads/8 calls exact with no constructor-call NOP')
 print('PASS opcode 0x52: native helper-fallthrough/JE-to-raw operand branches, receiver-before-duration conversion, distinct mode/start/end receiver lifetimes, and both scoped setter NOPs; 667B/141 heads/12 calls vs native 668B/141/12')
 print('PASS opcode 0x63: helper-first integer conversion and direct prvalue binding to set_end(const T&); 460B/99 heads/9 calls vs native 461B/99/9 with all six call-boundary NOPs')
 print('PASS opcode 0x5C: ten helper-fallthrough/JE-to-raw selectors, first conditional result stored directly in tangent Vector3, duration receiver evaluated before its selector, scoped end-Vector3 setter; 1349B/281 heads/21 calls vs native 1348B/281/21, 10/1/12 branches and all five call-boundary NOP ordinals exact')
 print('PASS opcodes 0x66/0x6B: vector_68/vector_58 reference arguments and final-call scopes; both cases are 402B/89 heads/5 calls exact with helper-fallthrough selectors and native call-boundary NOPs')
 print('PASS opcode 0x33: ordered comparison and native epilogue fallthrough: all 17 local E8 offsets match, 862B/201 heads vs native 859B/200 heads')
 print(f'PASS lexical lifetime stack frame: 0x{candidate_frame:x}')
 print(f'PASS all {len(calls)} candidate E8 targets exactly match the original 505-call target multiset')
 print(f'CALL-SITE FRONTIER: {matched_call_sites}/505 physical E8 offsets match; absolute offset delta {call_offset_delta}; opcode 0x71 local sites 4/4 and opcode 4 local sites 2/2 and opcode 6 local sites 2/2 exact')
 print(f'CALL/NOP FRONTIER: all {len(native_call_nop_ordinals)} native call-boundary NOP ordinals are present; {len(candidate_only_call_nops)} candidate-only call-NOPs remain at ordinals {sorted(candidate_only_call_nops)}')
 print(f'CALL-TARGET ORDER: {matched_call_targets}/505 sequence positions match; opcode 0x47 is 16/16, opcode 2/3 is 25/25, opcode 0x69 is 16/16, opcode 0x50 is 7/7 and opcode 0x55 is 7/7 and opcode 0x54 is 3/3 and opcode 0x6B is 3/3 and opcode 0x66 is 3/3; all 505 call targets are in native order')
 print('PASS original child-spawn ordering: six discarded child/effect parent-pointer lifetimes, 2 resolve+two-float writebacks, and 1 parent-pointer child-update+Vector3 transform sequence')
 print(f'NONEXACT contribution: {len(body)}B = {len(code)}B code + {jump_table_size}B {CANDIDATE_JUMP_TABLE_ENTRIES}-entry switch table + {DISPATCH_TABLE_SIZE}B compiler-generated opcode map')
 print(f'Code decode: {len(ins)} instructions, {len(calls)} E8, {len(dir32_relocations)} DIR32 ({label_dir32} local-label + {sum(external_dir32.values())} external data/constructor/cookie relocations)')
 print(f'Code-length delta vs original executable body: {len(code)-ORIGINAL_SIZE:+}B; original has {ORIGINAL_HIGHLOW} HIGHLOW fields; no exactness claim')

def main():
 original_targets=verify_original();compile_candidate(original_targets)
if __name__=='__main__':main()
