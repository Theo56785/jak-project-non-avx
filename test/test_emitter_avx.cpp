#include "goalc/emitter/CodeTester.h"
#include "goalc/emitter/IGen.h"
#include "gtest/gtest.h"

using namespace emitter;

// Helper to check that no VEX bytes (0xC4, 0xC5) are emitted
void check_no_vex(const std::string& hex) {
  // The hex string from dump_to_hex_string(true) is lowercase without spaces
  // VEX prefixes are 0xC4 (3-byte) or 0xC5 (2-byte) -> "c4" or "c5" in hex string
  EXPECT_EQ(hex.find("c4"), std::string::npos) << "Found VEX byte 0xC4 in: " << hex;
  EXPECT_EQ(hex.find("c5"), std::string::npos) << "Found VEX byte 0xC5 in: " << hex;
}

// Helper to run a test and print the hex for manual expected-value updates
void run_and_print_hex(const char* test_name, CodeTester& tester) {
  std::string hex = tester.dump_to_hex_string(true);
  check_no_vex(hex);
  printf("%s: %s\n", test_name, hex.c_str());
}

TEST(EmitterAVX, VF_NOP) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::nop_vf(tester.generator()));
  run_and_print_hex("VF_NOP", tester);
  EXPECT_EQ(tester.dump_to_hex_string(true), "d9d0");
}

TEST(EmitterAVX, WAIT_VF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::wait_vf(tester.generator()));
  run_and_print_hex("WAIT_VF", tester);
  EXPECT_EQ(tester.dump_to_hex_string(true), "9b");
}

TEST(EmitterAVX, MOV_VF) {
  CodeTester tester;
  tester.init_code_buffer(10000);
  for (int i = 0; i < 16; i++) {
    for (int j = 0; j < 16; j++) {
      tester.emit(IGen::mov_vf_vf(tester.generator(), XMM0 + i, XMM0 + j));
    }
  }

  run_and_print_hex("MOV_VF", tester);
  // Verify no VEX bytes
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, LoadVF_Reg) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::loadvf_gpr64_plus_gpr64(tester.generator(), XMM0 + 3, RSI, R15));
  tester.emit(IGen::loadvf_gpr64_plus_gpr64(tester.generator(), XMM0 + 3, R12, R15));
  tester.emit(IGen::loadvf_gpr64_plus_gpr64(tester.generator(), XMM0 + 13, RSI, R15));
  tester.emit(IGen::loadvf_gpr64_plus_gpr64(tester.generator(), XMM0 + 13, R12, R15));

  run_and_print_hex("LoadVF_Reg", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, LoadVF_RegS8) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::loadvf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 3, RSI, R15, -3));
  tester.emit(IGen::loadvf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 3, R12, R15, -3));
  tester.emit(IGen::loadvf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 13, RSI, R15, -3));
  tester.emit(IGen::loadvf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 13, R12, R15, -3));

  run_and_print_hex("LoadVF_RegS8", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, LoadVF_RegS32) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(
      IGen::loadvf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 3, RSI, R15, -0x100));
  tester.emit(
      IGen::loadvf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 3, R12, R15, -0x100));
  tester.emit(
      IGen::loadvf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 13, RSI, R15, -0x100));
  tester.emit(
      IGen::loadvf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 13, R12, R15, -0x100));

  run_and_print_hex("LoadVF_RegS32", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, StoreVF_Reg) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::storevf_gpr64_plus_gpr64(tester.generator(), XMM0 + 3, RSI, R15));
  tester.emit(IGen::storevf_gpr64_plus_gpr64(tester.generator(), XMM0 + 3, R12, R15));
  tester.emit(IGen::storevf_gpr64_plus_gpr64(tester.generator(), XMM0 + 13, RSI, R15));
  tester.emit(IGen::storevf_gpr64_plus_gpr64(tester.generator(), XMM0 + 13, R12, R15));

  run_and_print_hex("StoreVF_Reg", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, StoreVF_RegS8) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::storevf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 3, RSI, R15, -3));
  tester.emit(IGen::storevf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 3, R12, R15, -3));
  tester.emit(IGen::storevf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 13, RSI, R15, -3));
  tester.emit(IGen::storevf_gpr64_plus_gpr64_plus_s8(tester.generator(), XMM0 + 13, R12, R15, -3));

  run_and_print_hex("StoreVF_RegS8", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, StoreVF_RegS32) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(
      IGen::storevf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 3, RSI, R15, -0x100));
  tester.emit(
      IGen::storevf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 3, R12, R15, -0x100));
  tester.emit(
      IGen::storevf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 13, RSI, R15, -0x100));
  tester.emit(
      IGen::storevf_gpr64_plus_gpr64_plus_s32(tester.generator(), XMM0 + 13, R12, R15, -0x100));

  run_and_print_hex("StoreVF_RegS32", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, MulVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::mul_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("MulVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, ShuffleVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::shuffle_vf(tester.generator(), XMM0 + 3, XMM0 + 4, 1, 3, 2, 1));
  tester.emit(IGen::shuffle_vf(tester.generator(), XMM0 + 3, XMM0 + 14, 1, 3, 2, 1));
  tester.emit(IGen::shuffle_vf(tester.generator(), XMM0 + 13, XMM0 + 4, 1, 3, 2, 1));
  tester.emit(IGen::shuffle_vf(tester.generator(), XMM0 + 13, XMM0 + 14, 1, 3, 2, 1));

  run_and_print_hex("ShuffleVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, SplatVF_X) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 4, Register::VF_ELEMENT::X));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 14, Register::VF_ELEMENT::X));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 4, Register::VF_ELEMENT::X));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 14, Register::VF_ELEMENT::X));

  run_and_print_hex("SplatVF_X", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, SplatVF_Y) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 4, Register::VF_ELEMENT::Y));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 14, Register::VF_ELEMENT::Y));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 4, Register::VF_ELEMENT::Y));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 14, Register::VF_ELEMENT::Y));

  run_and_print_hex("SplatVF_Y", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, SplatVF_Z) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 4, Register::VF_ELEMENT::Z));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 14, Register::VF_ELEMENT::Z));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 4, Register::VF_ELEMENT::Z));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 14, Register::VF_ELEMENT::Z));

  run_and_print_hex("SplatVF_Z", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, SplatVF_W) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 4, Register::VF_ELEMENT::W));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 3, XMM0 + 14, Register::VF_ELEMENT::W));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 4, Register::VF_ELEMENT::W));
  tester.emit(IGen::splat_vf(tester.generator(), XMM0 + 13, XMM0 + 14, Register::VF_ELEMENT::W));

  run_and_print_hex("SplatVF_W", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, XorVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::xor_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("XorVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, SubVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::sub_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("SubVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, AddVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::add_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("AddVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, MaxVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::max_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("MaxVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, MinVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::min_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("MinVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, BlendVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3, 3));
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13, 3));
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3, 3));
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13, 3));
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3, 3));
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13, 3));
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3, 3));
  tester.emit(IGen::blend_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13, 3));

  run_and_print_hex("BlendVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, DivVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::div_vf(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("DivVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, SqrtVF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::sqrt_vf(tester.generator(), XMM0 + 3, XMM0 + 4));
  tester.emit(IGen::sqrt_vf(tester.generator(), XMM0 + 3, XMM0 + 14));
  tester.emit(IGen::sqrt_vf(tester.generator(), XMM0 + 13, XMM0 + 4));
  tester.emit(IGen::sqrt_vf(tester.generator(), XMM0 + 13, XMM0 + 14));

  run_and_print_hex("SqrtVF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, RIP) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::loadvf_rip_plus_s32(tester.generator(), XMM0 + 3, -123));
  tester.emit(IGen::loadvf_rip_plus_s32(tester.generator(), XMM0 + 13, -123));

  run_and_print_hex("RIP", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, ITOF) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::itof_vf(tester.generator(), XMM0 + 3, XMM0 + 4));
  tester.emit(IGen::itof_vf(tester.generator(), XMM0 + 3, XMM0 + 14));
  tester.emit(IGen::itof_vf(tester.generator(), XMM0 + 13, XMM0 + 4));
  tester.emit(IGen::itof_vf(tester.generator(), XMM0 + 13, XMM0 + 14));

  run_and_print_hex("ITOF", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, FTOI) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::ftoi_vf(tester.generator(), XMM0 + 3, XMM0 + 4));
  tester.emit(IGen::ftoi_vf(tester.generator(), XMM0 + 3, XMM0 + 14));
  tester.emit(IGen::ftoi_vf(tester.generator(), XMM0 + 13, XMM0 + 4));
  tester.emit(IGen::ftoi_vf(tester.generator(), XMM0 + 13, XMM0 + 14));

  run_and_print_hex("FTOI", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSRAD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pw_sra(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::pw_sra(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::pw_sra(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::pw_sra(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSRAD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSRLD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pw_srl(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::pw_srl(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::pw_srl(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::pw_srl(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSRLD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSLLD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pw_sll(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::pw_sll(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::pw_sll(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::pw_sll(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSLLD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPCMPEQB) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_b(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPCMPEQB", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPCMPEQW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_h(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPCMPEQW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPCMPEQD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_e_w(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPCMPEQD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPCMPGTB) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_b(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPCMPGTB", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPCMPGTW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_h(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPCMPGTW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPCMPGTD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_compare_gt_w(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPCMPGTD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKLBW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextlb_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKLBW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKLWD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextlh_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKLWD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKLDQ) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextlw_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKLDQ", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKHBW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextub_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKHBW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKHWD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextuh_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKHWD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKHDQ) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pextuw_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKHDQ", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKLQDQ) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pcpyld_swapped(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKLQDQ", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPUNPCKHQDQ) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::pcpyud(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPUNPCKHQDQ", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSRLDQ) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::vpsrldq(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::vpsrldq(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::vpsrldq(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::vpsrldq(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSRLDQ", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSLLDQ) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::vpslldq(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::vpslldq(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::vpslldq(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::vpslldq(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSLLDQ", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSHUFLW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::vpshuflw(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::vpshuflw(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::vpshuflw(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::vpshuflw(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSHUFLW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSHUFHW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::vpshufhw(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::vpshufhw(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::vpshufhw(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::vpshufhw(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSHUFHW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, movq_to_gpr_from_xmm) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::movq_gpr64_f64(tester.generator(), RSP, XMM0 + 3));
  tester.emit(IGen::movq_gpr64_f64(tester.generator(), RSP, XMM0 + 13));
  tester.emit(IGen::movq_gpr64_f64(tester.generator(), R12, XMM0 + 3));
  tester.emit(IGen::movq_gpr64_f64(tester.generator(), R12, XMM0 + 13));

  run_and_print_hex("movq_to_gpr_from_xmm", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, movq_to_xmm_from_gpr) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::movq_f64_gpr64(tester.generator(), XMM0 + 3, RSP));
  tester.emit(IGen::movq_f64_gpr64(tester.generator(), XMM0 + 13, RSP));
  tester.emit(IGen::movq_f64_gpr64(tester.generator(), XMM0 + 3, R12));
  tester.emit(IGen::movq_f64_gpr64(tester.generator(), XMM0 + 13, R12));

  run_and_print_hex("movq_to_xmm_from_gpr", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSUBD) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::vpsubd(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPSUBD", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPOR) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_or(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPOR", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPADDB) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_add_byte(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPADDB", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPXOR) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_xor(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPXOR", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPAND) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::parallel_bitwise_and(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPAND", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPACKUSWB) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 3, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 3, XMM0 + 13, XMM0 + 13));
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 3));
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 13, XMM0 + 3, XMM0 + 13));
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 3));
  tester.emit(IGen::vpackuswb(tester.generator(), XMM0 + 13, XMM0 + 13, XMM0 + 13));

  run_and_print_hex("VPACKUSWB", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSRLW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::ph_srl(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::ph_srl(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::ph_srl(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::ph_srl(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSRLW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}

TEST(EmitterAVX, VPSLLW) {
  CodeTester tester;
  tester.init_code_buffer(1024);
  tester.emit(IGen::ph_sll(tester.generator(), XMM0 + 3, XMM0 + 4, 3));
  tester.emit(IGen::ph_sll(tester.generator(), XMM0 + 3, XMM0 + 14, 4));
  tester.emit(IGen::ph_sll(tester.generator(), XMM0 + 13, XMM0 + 4, 5));
  tester.emit(IGen::ph_sll(tester.generator(), XMM0 + 13, XMM0 + 14, 6));

  run_and_print_hex("VPSLLW", tester);
  check_no_vex(tester.dump_to_hex_string(true));
}
