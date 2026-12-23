#include "IGenX86.h"

#include <stdexcept>

#include "goalc/emitter/InstructionSet.h"

namespace emitter {
namespace IGen {
namespace X86 {

const auto instr_set = emitter::InstructionSet::X86;

InstructionX86 mov_gpr64_gpr64(Register dst, Register src) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex(src.hw_id(instr_set), dst.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 mov_gpr64_u64(Register dst, uint64_t val) {
  ASSERT(dst.is_gpr(instr_set));
  bool rex_b = false;
  auto dst_hw_id = dst.hw_id(instr_set);
  if (dst_hw_id >= 8) {
    dst_hw_id -= 8;
    rex_b = true;
  }
  InstructionX86 instr(0xb8 + dst_hw_id);
  instr.set(REX(true, false, false, rex_b));
  instr.set(Imm(8, val));
  return instr;
}

InstructionX86 mov_gpr64_u32(Register dst, uint64_t val) {
  ASSERT(val <= UINT32_MAX);
  ASSERT(dst.is_gpr(instr_set));
  auto dst_hw_id = dst.hw_id(instr_set);
  bool rex_b = false;
  if (dst_hw_id >= 8) {
    dst_hw_id -= 8;
    rex_b = true;
  }

  InstructionX86 instr(0xb8 + dst_hw_id);
  if (rex_b) {
    instr.set(REX(false, false, false, rex_b));
  }
  instr.set(Imm(4, val));
  return instr;
}

InstructionX86 mov_gpr64_s32(Register dst, int64_t val) {
  ASSERT(val >= INT32_MIN && val <= INT32_MAX);
  ASSERT(dst.is_gpr(instr_set));
  InstructionX86 instr(0xc7);
  instr.set_modrm_and_rex(0, dst.hw_id(instr_set), 3, true);
  instr.set(Imm(4, val));
  return instr;
}

InstructionX86 movd_gpr32_f32(Register dst, Register src) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0x66);
  instr.set_op2(0x0f);
  instr.set_op3(0x7e);
  instr.set_modrm_and_rex(src.hw_id(instr_set), dst.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 movd_f32_gpr32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_gpr(instr_set));
  InstructionX86 instr(0x66);
  instr.set_op2(0x0f);
  instr.set_op3(0x6e);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 movq_gpr64_f64(Register dst, Register src) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0x66);
  instr.set_op2(0x0f);
  instr.set_op3(0x7e);
  instr.set_modrm_and_rex(src.hw_id(instr_set), dst.hw_id(instr_set), 3, true);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 movq_f64_gpr64(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_gpr(instr_set));
  InstructionX86 instr(0x66);
  instr.set_op2(0x0f);
  instr.set_op3(0x6e);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, true);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 mov_f32_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x10);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load8s_gpr64_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbe);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set), true, false);
  return instr;
}

InstructionX86 store8_gpr64_gpr64_plus_gpr64(Register addr1, Register addr2, Register value) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0x88);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set));
  if (value.id() > RBX) {
    instr.add_rex();
  }
  return instr;
}

InstructionX86 load8s_gpr64_gpr64_plus_gpr64_plus_s8(Register dst,
                                                     Register addr1,
                                                     Register addr2,
                                                     s64 offset) {
  // movsx r64, byte ptr [base + index + disp8]
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbe);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store8_gpr64_gpr64_plus_gpr64_plus_s8(Register addr1,
                                                     Register addr2,
                                                     Register value,
                                                     s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x88);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, false);
  if (value.id() > RBX) {
    instr.add_rex();
  }
  return instr;
}

InstructionX86 load8s_gpr64_gpr64_plus_gpr64_plus_s32(Register dst,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbe);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store8_gpr64_gpr64_plus_gpr64_plus_s32(Register addr1,
                                                      Register addr2,
                                                      Register value,
                                                      s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x88);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, false);
  if (value.id() > RBX) {
    instr.add_rex();
  }
  return instr;
}

InstructionX86 load8u_gpr64_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb6);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set), true, false);
  return instr;
}

InstructionX86 load8u_gpr64_gpr64_plus_gpr64_plus_s8(Register dst,
                                                     Register addr1,
                                                     Register addr2,
                                                     s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb6);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load8u_gpr64_gpr64_plus_gpr64_plus_s32(Register dst,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb6);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load16s_gpr64_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbf);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set), true, false);
  return instr;
}

InstructionX86 store16_gpr64_gpr64_plus_gpr64(Register addr1, Register addr2, Register value) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0x66);
  instr.set_op2(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store16_gpr64_gpr64_plus_gpr64_plus_s8(Register addr1,
                                                      Register addr2,
                                                      Register value,
                                                      s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x66);
  instr.set_op2(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store16_gpr64_gpr64_plus_gpr64_plus_s32(Register addr1,
                                                       Register addr2,
                                                       Register value,
                                                       s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x66);
  instr.set_op2(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load16s_gpr64_gpr64_plus_gpr64_plus_s8(Register dst,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbf);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load16s_gpr64_gpr64_plus_gpr64_plus_s32(Register dst,
                                                       Register addr1,
                                                       Register addr2,
                                                       s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbf);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load16u_gpr64_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb7);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set), true, false);
  return instr;
}

InstructionX86 load16u_gpr64_gpr64_plus_gpr64_plus_s8(Register dst,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb7);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load16u_gpr64_gpr64_plus_gpr64_plus_s32(Register dst,
                                                       Register addr1,
                                                       Register addr2,
                                                       s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb7);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load32s_gpr64_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0x63);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set), true);
  return instr;
}

InstructionX86 store32_gpr64_gpr64_plus_gpr64(Register addr1, Register addr2, Register value) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set));
  return instr;
}

InstructionX86 load32s_gpr64_gpr64_plus_gpr64_plus_s8(Register dst,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x63);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store32_gpr64_gpr64_plus_gpr64_plus_s8(Register addr1,
                                                      Register addr2,
                                                      Register value,
                                                      s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, false);
  return instr;
}

InstructionX86 load32s_gpr64_gpr64_plus_gpr64_plus_s32(Register dst,
                                                       Register addr1,
                                                       Register addr2,
                                                       s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x63);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store32_gpr64_gpr64_plus_gpr64_plus_s32(Register addr1,
                                                       Register addr2,
                                                       Register value,
                                                       s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, false);
  return instr;
}

InstructionX86 load32u_gpr64_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set));
  return instr;
}

InstructionX86 load32u_gpr64_gpr64_plus_gpr64_plus_s8(Register dst,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, false);
  return instr;
}

InstructionX86 load32u_gpr64_gpr64_plus_gpr64_plus_s32(Register dst,
                                                       Register addr1,
                                                       Register addr2,
                                                       s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, false);
  return instr;
}

InstructionX86 load64_gpr64_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set), true);
  return instr;
}

InstructionX86 store64_gpr64_gpr64_plus_gpr64(Register addr1, Register addr2, Register value) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set), true);
  return instr;
}

InstructionX86 load64_gpr64_gpr64_plus_gpr64_plus_s8(Register dst,
                                                     Register addr1,
                                                     Register addr2,
                                                     s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store64_gpr64_gpr64_plus_gpr64_plus_s8(Register addr1,
                                                      Register addr2,
                                                      Register value,
                                                      s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                   addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load64_gpr64_gpr64_plus_gpr64_plus_s32(Register dst,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(dst.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store64_gpr64_gpr64_plus_gpr64_plus_s32(Register addr1,
                                                       Register addr2,
                                                       Register value,
                                                       s64 offset) {
  ASSERT(value.is_gpr(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                    addr2.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store_goal_gpr(Register addr, Register value, Register off, int offset, int size) {
  switch (size) {
    case 1:
      if (offset == 0) {
        return store8_gpr64_gpr64_plus_gpr64(addr, off, value);
      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        return store8_gpr64_gpr64_plus_gpr64_plus_s8(addr, off, value, offset);
      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        return store8_gpr64_gpr64_plus_gpr64_plus_s32(addr, off, value, offset);
      } else {
        ASSERT(false);
      }
    case 2:
      if (offset == 0) {
        return store16_gpr64_gpr64_plus_gpr64(addr, off, value);
      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        return store16_gpr64_gpr64_plus_gpr64_plus_s8(addr, off, value, offset);
      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        return store16_gpr64_gpr64_plus_gpr64_plus_s32(addr, off, value, offset);
      } else {
        ASSERT(false);
      }
    case 4:
      if (offset == 0) {
        return store32_gpr64_gpr64_plus_gpr64(addr, off, value);
      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        return store32_gpr64_gpr64_plus_gpr64_plus_s8(addr, off, value, offset);
      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        return store32_gpr64_gpr64_plus_gpr64_plus_s32(addr, off, value, offset);
      } else {
        ASSERT(false);
      }
    case 8:
      if (offset == 0) {
        return store64_gpr64_gpr64_plus_gpr64(addr, off, value);
      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        return store64_gpr64_gpr64_plus_gpr64_plus_s8(addr, off, value, offset);
      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        return store64_gpr64_gpr64_plus_gpr64_plus_s32(addr, off, value, offset);
      } else {
        ASSERT(false);
      }
    default:
      ASSERT(false);
      return {0};
  }
}

InstructionX86 load_goal_gpr(Register dst,
                             Register addr,
                             Register off,
                             int offset,
                             int size,
                             bool sign_extend) {
  switch (size) {
    case 1:
      if (offset == 0) {
        if (sign_extend) {
          return load8s_gpr64_gpr64_plus_gpr64(dst, addr, off);
        } else {
          return load8u_gpr64_gpr64_plus_gpr64(dst, addr, off);
        }
      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        if (sign_extend) {
          return load8s_gpr64_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);
        } else {
          return load8u_gpr64_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);
        }
      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        if (sign_extend) {
          return load8s_gpr64_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);
        } else {
          return load8u_gpr64_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);
        }
      } else {
        ASSERT(false);
      }
    case 2:
      if (offset == 0) {
        if (sign_extend) {
          return load16s_gpr64_gpr64_plus_gpr64(dst, addr, off);
        } else {
          return load16u_gpr64_gpr64_plus_gpr64(dst, addr, off);
        }
      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        if (sign_extend) {
          return load16s_gpr64_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);
        } else {
          return load16u_gpr64_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);
        }
      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        if (sign_extend) {
          return load16s_gpr64_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);
        } else {
          return load16u_gpr64_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);
        }
      } else {
        ASSERT(false);
      }
    case 4:
      if (offset == 0) {
        if (sign_extend) {
          return load32s_gpr64_gpr64_plus_gpr64(dst, addr, off);
        } else {
          return load32u_gpr64_gpr64_plus_gpr64(dst, addr, off);
        }
      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        if (sign_extend) {
          return load32s_gpr64_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);
        } else {
          return load32u_gpr64_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);
        }
      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        if (sign_extend) {
          return load32s_gpr64_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);
        } else {
          return load32u_gpr64_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);
        }
      } else {
        ASSERT(false);
      }
    case 8:
      if (offset == 0) {
        return load64_gpr64_gpr64_plus_gpr64(dst, addr, off);

      } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
        return load64_gpr64_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);

      } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
        return load64_gpr64_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);

      } else {
        ASSERT(false);
      }
    default:
      ASSERT(false);
      return {0};
  }
}

InstructionX86 store32_simd32_gpr64_plus_gpr64(Register addr1, Register addr2, Register xmm_value) {
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x11);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(xmm_value.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set));

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load32_simd32_gpr64_plus_gpr64(Register simd_dest, Register addr1, Register addr2) {
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x10);
  instr.set_modrm_and_rex_for_reg_plus_reg_addr(simd_dest.hw_id(instr_set), addr1.hw_id(instr_set),
                                                addr2.hw_id(instr_set));

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store32_simd32_gpr64_plus_gpr64_plus_s8(Register addr1,
                                                       Register addr2,
                                                       Register xmm_value,
                                                       s64 offset) {
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x11);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(
      xmm_value.hw_id(instr_set), addr1.hw_id(instr_set), addr2.hw_id(instr_set), offset, false);

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load32_simd32_gpr64_plus_gpr64_plus_s8(Register simd_dest,
                                                      Register addr1,
                                                      Register addr2,
                                                      s64 offset) {
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x10);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s8(
      simd_dest.hw_id(instr_set), addr1.hw_id(instr_set), addr2.hw_id(instr_set), offset, false);

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store32_simd32_gpr64_plus_gpr64_plus_s32(Register addr1,
                                                        Register addr2,
                                                        Register xmm_value,
                                                        s64 offset) {
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x11);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(
      xmm_value.hw_id(instr_set), addr1.hw_id(instr_set), addr2.hw_id(instr_set), offset, false);

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 lea_reg_plus_off32(Register dest, Register base, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(base.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x8d);
  instr.set_modrm_rex_sib_for_reg_reg_disp(dest.hw_id(instr_set), 2, base.hw_id(instr_set), true);
  instr.set(Imm(4, offset));
  return instr;
}

InstructionX86 lea_reg_plus_off8(Register dest, Register base, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(base.is_gpr(instr_set));
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x8d);
  instr.set_modrm_rex_sib_for_reg_reg_disp(dest.hw_id(instr_set), 1, base.hw_id(instr_set), true);
  instr.set(Imm(1, offset));
  return instr;
}

InstructionX86 lea_reg_plus_off(Register dest, Register base, s64 offset) {
  if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return lea_reg_plus_off8(dest, base, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return lea_reg_plus_off32(dest, base, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

InstructionX86 store32_simd32_gpr64_plus_s32(Register base, Register xmm_value, s64 offset) {
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(base.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x11);
  instr.set_modrm_rex_sib_for_reg_reg_disp(xmm_value.hw_id(instr_set), 2, base.hw_id(instr_set),
                                           false);
  instr.set(Imm(4, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store32_simd32_gpr64_plus_s8(Register base, Register xmm_value, s64 offset) {
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(base.is_gpr(instr_set));
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x11);
  instr.set_modrm_rex_sib_for_reg_reg_disp(xmm_value.hw_id(instr_set), 1, base.hw_id(instr_set),
                                           false);
  instr.set(Imm(1, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load32_simd32_gpr64_plus_gpr64_plus_s32(Register simd_dest,
                                                       Register addr1,
                                                       Register addr2,
                                                       s64 offset) {
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x10);
  instr.set_modrm_and_rex_for_reg_plus_reg_plus_s32(
      simd_dest.hw_id(instr_set), addr1.hw_id(instr_set), addr2.hw_id(instr_set), offset, false);

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load32_simd32_gpr64_plus_s32(Register simd_dest, Register base, s64 offset) {
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(base.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x10);
  instr.set_modrm_rex_sib_for_reg_reg_disp(simd_dest.hw_id(instr_set), 2, base.hw_id(instr_set),
                                           false);
  instr.set(Imm(4, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load32_simd32_gpr64_plus_s8(Register simd_dest, Register base, s64 offset) {
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(base.is_gpr(instr_set));
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x10);
  instr.set_modrm_rex_sib_for_reg_reg_disp(simd_dest.hw_id(instr_set), 1, base.hw_id(instr_set),
                                           false);
  instr.set(Imm(1, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load_goal_simd32(Register simd_dest, Register addr, Register off, s64 offset) {
  if (offset == 0) {
    return load32_simd32_gpr64_plus_gpr64(simd_dest, addr, off);
  } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return load32_simd32_gpr64_plus_gpr64_plus_s8(simd_dest, addr, off, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return load32_simd32_gpr64_plus_gpr64_plus_s32(simd_dest, addr, off, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

InstructionX86 store_goal_simd32(Register addr, Register xmm_value, Register off, s64 offset) {
  if (offset == 0) {
    return store32_simd32_gpr64_plus_gpr64(addr, off, xmm_value);
  } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return store32_simd32_gpr64_plus_gpr64_plus_s8(addr, off, xmm_value, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return store32_simd32_gpr64_plus_gpr64_plus_s32(addr, off, xmm_value, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

InstructionX86 store_reg_offset_simd32(Register base, Register xmm_value, s64 offset) {
  ASSERT(base.is_gpr(instr_set));
  ASSERT(xmm_value.is_xmm(instr_set));
  if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return store32_simd32_gpr64_plus_s8(base, xmm_value, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return store32_simd32_gpr64_plus_s32(base, xmm_value, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

InstructionX86 load_reg_offset_simd32(Register simd_dest, Register base, s64 offset) {
  ASSERT(base.is_gpr(instr_set));
  ASSERT(simd_dest.is_xmm(instr_set));
  if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return load32_simd32_gpr64_plus_s8(simd_dest, base, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return load32_simd32_gpr64_plus_s32(simd_dest, base, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

InstructionX86 store128_gpr64_simd128(Register gpr_addr, Register xmm_value) {
  ASSERT(gpr_addr.is_gpr(instr_set));
  ASSERT(xmm_value.is_xmm(instr_set));
  InstructionX86 instr(0x66);

  instr.set_op2(0x0f);
  instr.set_op3(0x7f);
  instr.set_modrm_and_rex_for_reg_addr(xmm_value.hw_id(instr_set), gpr_addr.hw_id(instr_set),
                                       false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store128_gpr64_simd128_s32(Register gpr_addr, Register xmm_value, s64 offset) {
  ASSERT(gpr_addr.is_gpr(instr_set));
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x66);

  instr.set_op2(0x0f);
  instr.set_op3(0x7f);
  instr.set_modrm_rex_sib_for_reg_reg_disp(xmm_value.hw_id(instr_set), 2, gpr_addr.hw_id(instr_set),
                                           false);
  instr.set(Imm(4, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store128_gpr64_simd128_s8(Register gpr_addr, Register xmm_value, s64 offset) {
  ASSERT(gpr_addr.is_gpr(instr_set));
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x66);

  instr.set_op2(0x0f);
  instr.set_op3(0x7f);
  instr.set_modrm_rex_sib_for_reg_reg_disp(xmm_value.hw_id(instr_set), 1, gpr_addr.hw_id(instr_set),
                                           false);
  instr.set(Imm(1, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load128_simd128_gpr64(Register simd_dest, Register gpr_addr) {
  ASSERT(gpr_addr.is_gpr(instr_set));
  ASSERT(simd_dest.is_xmm(instr_set));
  InstructionX86 instr(0x66);

  instr.set_op2(0x0f);
  instr.set_op3(0x6f);
  instr.set_modrm_and_rex_for_reg_addr(simd_dest.hw_id(instr_set), gpr_addr.hw_id(instr_set),
                                       false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load128_simd128_gpr64_s32(Register simd_dest, Register gpr_addr, s64 offset) {
  ASSERT(gpr_addr.is_gpr(instr_set));
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x66);

  instr.set_op2(0x0f);
  instr.set_op3(0x6f);
  instr.set_modrm_rex_sib_for_reg_reg_disp(simd_dest.hw_id(instr_set), 2, gpr_addr.hw_id(instr_set),
                                           false);
  instr.set(Imm(4, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load128_simd128_gpr64_s8(Register simd_dest, Register gpr_addr, s64 offset) {
  ASSERT(gpr_addr.is_gpr(instr_set));
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);
  InstructionX86 instr(0x66);

  instr.set_op2(0x0f);
  instr.set_op3(0x6f);
  instr.set_modrm_rex_sib_for_reg_reg_disp(simd_dest.hw_id(instr_set), 1, gpr_addr.hw_id(instr_set),
                                           false);
  instr.set(Imm(1, offset));
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load128_simd128_reg_offset(Register simd_dest, Register base, s64 offset) {
  if (offset == 0) {
    return load128_simd128_gpr64(simd_dest, base);
  } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return load128_simd128_gpr64_s8(simd_dest, base, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return load128_simd128_gpr64_s32(simd_dest, base, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

InstructionX86 store128_simd128_reg_offset(Register base, Register xmm_val, s64 offset) {
  if (offset == 0) {
    return store128_gpr64_simd128(base, xmm_val);
  } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return store128_gpr64_simd128_s8(base, xmm_val, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return store128_gpr64_simd128_s32(base, xmm_val, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

InstructionX86 load64_pcRel_s32(Register dest, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load32s_pcRel_s32(Register dest, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x63);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load32u_pcRel_s32(Register dest, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x8b);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, false);
  return instr;
}

InstructionX86 load16u_pcRel_s32(Register dest, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb7);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load16s_pcRel_s32(Register dest, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbf);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load8u_pcRel_s32(Register dest, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xb6);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 load8s_pcRel_s32(Register dest, s64 offset) {
  ASSERT(dest.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0xf);
  instr.set_op2(0xbe);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 static_load(Register dest, s64 offset, int size, bool sign_extend) {
  switch (size) {
    case 1:
      if (sign_extend) {
        return load8s_pcRel_s32(dest, offset);
      } else {
        return load8u_pcRel_s32(dest, offset);
      }
      break;
    case 2:
      if (sign_extend) {
        return load16s_pcRel_s32(dest, offset);
      } else {
        return load16u_pcRel_s32(dest, offset);
      }
      break;
    case 4:
      if (sign_extend) {
        return load32s_pcRel_s32(dest, offset);
      } else {
        return load32u_pcRel_s32(dest, offset);
      }
      break;
    case 8:
      return load64_pcRel_s32(dest, offset);
    default:
      ASSERT(false);
  }
}

InstructionX86 store64_pcRel_s32(Register src, s64 offset) {
  ASSERT(src.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_rip_plus_s32(src.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 store32_pcRel_s32(Register src, s64 offset) {
  ASSERT(src.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x89);
  instr.set_modrm_and_rex_for_rip_plus_s32(src.hw_id(instr_set), offset, false);
  return instr;
}

InstructionX86 store16_pcRel_s32(Register src, s64 offset) {
  ASSERT(src.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x66);
  instr.set_op2(0x89);
  instr.set_modrm_and_rex_for_rip_plus_s32(src.hw_id(instr_set), offset, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 store8_pcRel_s32(Register src, s64 offset) {
  ASSERT(src.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x88);
  instr.set_modrm_and_rex_for_rip_plus_s32(src.hw_id(instr_set), offset, false);
  if (src.id() > RBX) {
    instr.add_rex();
  }
  return instr;
}

// NOTE - doesn't seem like our code even calls this, just implemented for completness (only the
// store f32 is ever used, and only in tests...)
InstructionX86 static_store(Register value, s64 offset, int size) {
  switch (size) {
    case 1:
      return store8_pcRel_s32(value, offset);
    case 2:
      return store16_pcRel_s32(value, offset);
    case 4:
      return store32_pcRel_s32(value, offset);
    case 8:
      return store64_pcRel_s32(value, offset);
    default:
      ASSERT(false);
  }
}

InstructionX86 static_addr(Register dst, s64 offset) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);
  InstructionX86 instr(0x8d);
  instr.set_modrm_and_rex_for_rip_plus_s32(dst.hw_id(instr_set), offset, true);
  return instr;
}

InstructionX86 static_load_f32(Register simd_dest, s64 offset) {
  ASSERT(simd_dest.is_xmm(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x10);
  instr.set_modrm_and_rex_for_rip_plus_s32(simd_dest.hw_id(instr_set), offset, false);

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 static_store_f32(Register xmm_value, s64 offset) {
  ASSERT(xmm_value.is_xmm(instr_set));
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);

  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x11);
  instr.set_modrm_and_rex_for_rip_plus_s32(xmm_value.hw_id(instr_set), offset, false);

  instr.swap_op0_rex();
  return instr;
}

InstructionX86 load64_gpr64_plus_s32(Register dst_reg, int32_t offset, Register src_reg) {
  ASSERT(dst_reg.is_gpr(instr_set));
  ASSERT(src_reg.is_gpr(instr_set));
  InstructionX86 instr(0x8b);
  instr.set_modrm_rex_sib_for_reg_reg_disp(dst_reg.hw_id(instr_set), 2, src_reg.hw_id(instr_set),
                                           true);
  instr.set_disp(Imm(4, offset));
  return instr;
}

InstructionX86 store64_gpr64_plus_s32(Register addr, int32_t offset, Register value) {
  ASSERT(addr.is_gpr(instr_set));
  ASSERT(value.is_gpr(instr_set));
  InstructionX86 instr(0x89);
  instr.set_modrm_rex_sib_for_reg_reg_disp(value.hw_id(instr_set), 2, addr.hw_id(instr_set), true);
  instr.set_disp(Imm(4, offset));
  return instr;
}

InstructionX86 ret() {
  return InstructionX86(0xc3);
}

InstructionX86 push_gpr64(Register reg) {
  ASSERT(reg.is_gpr(instr_set));
  if (reg.hw_id(instr_set) >= 8) {
    auto i = InstructionX86(0x50 + reg.hw_id(instr_set) - 8);
    i.set(REX(false, false, false, true));
    return i;
  }
  return InstructionX86(0x50 + reg.hw_id(instr_set));
}

InstructionX86 pop_gpr64(Register reg) {
  ASSERT(reg.is_gpr(instr_set));
  if (reg.hw_id(instr_set) >= 8) {
    auto i = InstructionX86(0x58 + reg.hw_id(instr_set) - 8);
    i.set(REX(false, false, false, true));
    return i;
  }
  return InstructionX86(0x58 + reg.hw_id(instr_set));
}

InstructionX86 call_r64(Register reg_) {
  ASSERT(reg_.is_gpr(instr_set));
  auto reg = reg_.hw_id(instr_set);
  InstructionX86 instr(0xff);
  if (reg >= 8) {
    instr.set(REX(false, false, false, true));
    reg -= 8;
  }
  ASSERT(reg < 8);
  ModRM mrm;
  mrm.rm = reg;
  mrm.reg_op = 2;
  mrm.mod = 3;
  instr.set(mrm);
  return instr;
}

InstructionX86 jmp_r64(Register reg_) {
  ASSERT(reg_.is_gpr(instr_set));
  auto reg = reg_.hw_id(instr_set);
  InstructionX86 instr(0xff);
  if (reg >= 8) {
    instr.set(REX(false, false, false, true));
    reg -= 8;
  }
  ASSERT(reg < 8);
  ModRM mrm;
  mrm.rm = reg;
  mrm.reg_op = 4;
  mrm.mod = 3;
  instr.set(mrm);
  return instr;
}

InstructionX86 sub_gpr64_imm8s(Register reg, int64_t imm) {
  ASSERT(reg.is_gpr(instr_set));
  ASSERT(imm >= INT8_MIN && imm <= INT8_MAX);

  InstructionX86 instr(0x83);
  instr.set_modrm_and_rex(5, reg.hw_id(instr_set), 3, true);
  instr.set(Imm(1, imm));
  return instr;
}

InstructionX86 sub_gpr64_imm32s(Register reg, int64_t imm) {
  ASSERT(reg.is_gpr(instr_set));
  ASSERT(imm >= INT32_MIN && imm <= INT32_MAX);
  InstructionX86 instr(0x81);
  instr.set_modrm_and_rex(5, reg.hw_id(instr_set), 3, true);
  instr.set(Imm(4, imm));
  return instr;
}

InstructionX86 add_gpr64_imm8s(Register reg, int64_t v) {
  ASSERT(v >= INT8_MIN && v <= INT8_MAX);
  InstructionX86 instr(0x83);
  instr.set_modrm_and_rex(0, reg.hw_id(instr_set), 3, true);
  instr.set(Imm(1, v));
  return instr;
}

InstructionX86 add_gpr64_imm32s(Register reg, int64_t v) {
  ASSERT(v >= INT32_MIN && v <= INT32_MAX);
  InstructionX86 instr(0x81);
  instr.set_modrm_and_rex(0, reg.hw_id(instr_set), 3, true);
  instr.set(Imm(4, v));
  return instr;
}

InstructionX86 add_gpr64_imm(Register reg, int64_t imm) {
  if (imm >= INT8_MIN && imm <= INT8_MAX) {
    return add_gpr64_imm8s(reg, imm);
  } else if (imm >= INT32_MIN && imm <= INT32_MAX) {
    return add_gpr64_imm32s(reg, imm);
  } else {
    throw std::runtime_error("Invalid `add` with reg[" + reg.print(instr_set) + "]/imm[" +
                             std::to_string(imm) + "]");
  }
}

InstructionX86 sub_gpr64_imm(Register reg, int64_t imm) {
  if (imm >= INT8_MIN && imm <= INT8_MAX) {
    return sub_gpr64_imm8s(reg, imm);
  } else if (imm >= INT32_MIN && imm <= INT32_MAX) {
    return sub_gpr64_imm32s(reg, imm);
  } else {
    throw std::runtime_error("Invalid `sub` with reg[" + reg.print(instr_set) + "]/imm[" +
                             std::to_string(imm) + "]");
  }
}

InstructionX86 add_gpr64_gpr64(Register dst, Register src) {
  InstructionX86 instr(0x01);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(src.hw_id(instr_set), dst.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 sub_gpr64_gpr64(Register dst, Register src) {
  InstructionX86 instr(0x29);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(src.hw_id(instr_set), dst.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 imul_gpr32_gpr32(Register dst, Register src) {
  InstructionX86 instr(0xf);
  instr.set_op2(0xaf);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  return instr;
}

InstructionX86 imul_gpr64_gpr64(Register dst, Register src) {
  InstructionX86 instr(0xf);
  instr.set_op2(0xaf);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 idiv_gpr32(Register reg) {
  InstructionX86 instr(0xf7);
  ASSERT(reg.is_gpr(instr_set));
  instr.set_modrm_and_rex(7, reg.hw_id(instr_set), 3, false);
  return instr;
}

InstructionX86 unsigned_div_gpr32(Register reg) {
  InstructionX86 instr(0xf7);
  ASSERT(reg.is_gpr(instr_set));
  instr.set_modrm_and_rex(6, reg.hw_id(instr_set), 3, false);
  return instr;
}

InstructionX86 cdq() {
  InstructionX86 instr(0x99);
  return instr;
}

InstructionX86 movsx_r64_r32(Register dst, Register src) {
  InstructionX86 instr(0x63);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 cmp_gpr64_gpr64(Register a, Register b) {
  InstructionX86 instr(0x3b);
  ASSERT(a.is_gpr(instr_set));
  ASSERT(b.is_gpr(instr_set));
  instr.set_modrm_and_rex(a.hw_id(instr_set), b.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 or_gpr64_gpr64(Register dst, Register src) {
  InstructionX86 instr(0x0b);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 and_gpr64_gpr64(Register dst, Register src) {
  InstructionX86 instr(0x23);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 xor_gpr64_gpr64(Register dst, Register src) {
  InstructionX86 instr(0x33);
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_gpr(instr_set));
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 not_gpr64(Register reg) {
  InstructionX86 instr(0xf7);
  ASSERT(reg.is_gpr(instr_set));
  instr.set_modrm_and_rex(2, reg.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 shl_gpr64_reg(Register reg, Register _) {
  // x86 is forced to use CL
  ASSERT(reg.is_gpr(instr_set));
  InstructionX86 instr(0xd3);
  instr.set_modrm_and_rex(4, reg.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 shr_gpr64_reg(Register reg, Register _) {
  // x86 is forced to use CL
  ASSERT(reg.is_gpr(instr_set));
  InstructionX86 instr(0xd3);
  instr.set_modrm_and_rex(5, reg.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 sar_gpr64_reg(Register reg, Register _) {
  // x86 is forced to use CL
  ASSERT(reg.is_gpr(instr_set));
  InstructionX86 instr(0xd3);
  instr.set_modrm_and_rex(7, reg.hw_id(instr_set), 3, true);
  return instr;
}

InstructionX86 shl_gpr64_u8(Register reg, uint8_t sa) {
  ASSERT(reg.is_gpr(instr_set));
  InstructionX86 instr(0xc1);
  instr.set_modrm_and_rex(4, reg.hw_id(instr_set), 3, true);
  instr.set(Imm(1, sa));
  return instr;
}

InstructionX86 shr_gpr64_u8(Register reg, uint8_t sa) {
  ASSERT(reg.is_gpr(instr_set));
  InstructionX86 instr(0xc1);
  instr.set_modrm_and_rex(5, reg.hw_id(instr_set), 3, true);
  instr.set(Imm(1, sa));
  return instr;
}

InstructionX86 sar_gpr64_u8(Register reg, uint8_t sa) {
  ASSERT(reg.is_gpr(instr_set));
  InstructionX86 instr(0xc1);
  instr.set_modrm_and_rex(7, reg.hw_id(instr_set), 3, true);
  instr.set(Imm(1, sa));
  return instr;
}

InstructionX86 jmp_imm() {
  InstructionX86 instr(0xe9);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 je_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x84);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jne_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x85);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jle_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x8e);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jge_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x8d);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jl_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x8c);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jg_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x8f);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jbe_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x86);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jae_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x83);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 jb_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x82);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 ja_imm() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x87);
  instr.set(Imm(4, 0));
  return instr;
}

InstructionX86 cmp_f32_f32(Register a, Register b) {
  ASSERT(a.is_xmm(instr_set));
  ASSERT(b.is_xmm(instr_set));
  InstructionX86 instr(0x0f);
  instr.set_op2(0x2e);
  instr.set_modrm_and_rex(a.hw_id(instr_set), b.hw_id(instr_set), 3, false);
  return instr;
}

InstructionX86 sqrt_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x51);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 mul_f32_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x59);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 div_f32_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x5e);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 sub_f32_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x5c);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 add_f32_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x58);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 min_f32_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x5d);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 max_f32_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x5f);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 int32_to_f32(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_gpr(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x2a);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 f32_to_int32(Register dst, Register src) {
  ASSERT(dst.is_gpr(instr_set));
  ASSERT(src.is_xmm(instr_set));
  InstructionX86 instr(0xf3);
  instr.set_op2(0x0f);
  instr.set_op3(0x2c);
  instr.set_modrm_and_rex(dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  instr.swap_op0_rex();
  return instr;
}

InstructionX86 nop() {
  InstructionX86 instr(0x90);
  return instr;
}

//! Emit UD2 because INT3 is reserved for debugger breakpoints.
InstructionX86 trap() {
  InstructionX86 instr(0x0f);
  instr.set_op2(0x0b);
  return instr;
}

InstructionX86 null() {
  InstructionX86 i(0);
  i.m_flags |= InstructionX86::kIsNull;
  return i;
}

InstructionX86 nop_vf() {
  InstructionX86 instr(0xd9);
  instr.set_op2(0xd0);
  return instr;
}

InstructionX86 wait_vf() {
  InstructionX86 instr(0x9B);
  return instr;
}

// SSE Legacy: MOVAPS - 0F 28 /r (load xmm from xmm/mem) or 0F 29 /r (store xmm to xmm/mem)
// For register-to-register move, use 0F 28 (movaps xmm1, xmm2)
InstructionX86 mov_vf_vf(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  instr.add_sse_subinstr(0, 0x0F, 0x28, 0,
                         dst.hw_id(instr_set), src.hw_id(instr_set), 3, false);
  return instr;
}

// SSE Legacy: MOVAPS load - 0F 28 /r
InstructionX86 loadvf_gpr64_plus_gpr64(Register dst, Register addr1, Register addr2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 addr1_id = addr1.hw_id(instr_set);
  u8 addr2_id = addr2.hw_id(instr_set);
  bool addr1_ext = addr1_id >= 8;
  bool addr2_ext = addr2_id >= 8;
  if (addr1_ext) addr1_id -= 8;
  if (addr2_ext) addr2_id -= 8;

  SIB sib;
  sib.scale = 0;
  u8 mod = 0;
  s64 disp = 0;
  u8 disp_size = 0;

  if (addr1 == RSP) {
    sib.index = addr2_id;
    sib.base = addr1_id;
  } else {
    sib.index = addr1_id;
    sib.base = addr2_id;
  }

  // Fix RBP/R13 (base=5) with mod=0: means [disp32] not [base+index]
  // Use mod=1 with disp8=0 instead
  if (sib.base == 5 && mod == 0) {
    mod = 1;
    disp = 0;
    disp_size = 1;
  }

  instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, 4, mod, false,
                         disp_size > 0, disp, disp_size, false, 0, 0, true, sib(), true, false);
  if (addr1_ext || addr2_ext || (dst_id >= 8)) {
    bool rex_b = addr2_ext;
    bool rex_r = dst_id >= 8;
    bool rex_x = addr1_ext;
    if (rex_b || rex_r || rex_x) {
      instr.sub_instrs[instr.sub_instr_count - 1].m_rex = REX(false, rex_r, rex_x, rex_b)();
      instr.sub_instrs[instr.sub_instr_count - 1].m_flags |= InstructionX86::kSetRex;
    }
  }
  return instr;
}

InstructionX86 loadvf_gpr64_plus_gpr64_plus_s8(Register dst,
                                               Register addr1,
                                               Register addr2,
                                               s64 offset) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 addr1_id = addr1.hw_id(instr_set);
  u8 addr2_id = addr2.hw_id(instr_set);
  bool addr1_ext = addr1_id >= 8;
  bool addr2_ext = addr2_id >= 8;
  if (addr1_ext) addr1_id -= 8;
  if (addr2_ext) addr2_id -= 8;

  SIB sib;
  sib.scale = 0;
  u8 mod = 1;
  s64 disp = offset;
  u8 disp_size = 1;

  if (addr1 == RSP) {
    sib.index = addr2_id;
    sib.base = addr1_id;
  } else {
    sib.index = addr1_id;
    sib.base = addr2_id;
  }

  // Fix RBP/R13 (base=5) with mod=1 and disp=0: fine, uses [base+index+disp8]
  // But if base=5 and disp!=0, it's fine

  instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, 4, mod, false,
                         true, offset, 1, false, 0, 0, true, sib(), true, false);
  if (addr1_ext || addr2_ext || (dst_id >= 8)) {
    bool rex_b = addr2_ext;
    bool rex_r = dst_id >= 8;
    bool rex_x = addr1_ext;
    if (rex_b || rex_r || rex_x) {
      instr.sub_instrs[instr.sub_instr_count - 1].m_rex = REX(false, rex_r, rex_x, rex_b)();
      instr.sub_instrs[instr.sub_instr_count - 1].m_flags |= InstructionX86::kSetRex;
    }
  }
  return instr;
}

InstructionX86 loadvf_gpr64_plus_gpr64_plus_s32(Register dst,
                                                Register addr1,
                                                Register addr2,
                                                s64 offset) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 addr1_id = addr1.hw_id(instr_set);
  u8 addr2_id = addr2.hw_id(instr_set);
  bool addr1_ext = addr1_id >= 8;
  bool addr2_ext = addr2_id >= 8;
  if (addr1_ext) addr1_id -= 8;
  if (addr2_ext) addr2_id -= 8;

  SIB sib;
  sib.scale = 0;
  u8 mod = 2;
  s64 disp = offset;
  u8 disp_size = 4;

  if (addr1 == RSP) {
    sib.index = addr2_id;
    sib.base = addr1_id;
  } else {
    sib.index = addr1_id;
    sib.base = addr2_id;
  }

  instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, 4, mod, false,
                         true, offset, 4, false, 0, 0, true, sib(), true, false);
  if (addr1_ext || addr2_ext || (dst_id >= 8)) {
    bool rex_b = addr2_ext;
    bool rex_r = dst_id >= 8;
    bool rex_x = addr1_ext;
    if (rex_b || rex_r || rex_x) {
      instr.sub_instrs[instr.sub_instr_count - 1].m_rex = REX(false, rex_r, rex_x, rex_b)();
      instr.sub_instrs[instr.sub_instr_count - 1].m_flags |= InstructionX86::kSetRex;
    }
  }
  return instr;
}

InstructionX86 load_goal_simd128(Register dst, Register addr, Register off, int offset) {
  if (offset == 0) {
    return loadvf_gpr64_plus_gpr64(dst, addr, off);
  } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return loadvf_gpr64_plus_gpr64_plus_s8(dst, addr, off, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return loadvf_gpr64_plus_gpr64_plus_s32(dst, addr, off, offset);
  } else {
    ASSERT(false);
    return {0};
  }
}

// SSE Legacy: MOVAPS store - 0F 29 /r
InstructionX86 storevf_gpr64_plus_gpr64(Register value, Register addr1, Register addr2) {
  ASSERT(value.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 val_id = value.hw_id(instr_set);
  u8 addr1_id = addr1.hw_id(instr_set);
  u8 addr2_id = addr2.hw_id(instr_set);
  bool addr1_ext = addr1_id >= 8;
  bool addr2_ext = addr2_id >= 8;
  if (addr1_ext) addr1_id -= 8;
  if (addr2_ext) addr2_id -= 8;

  SIB sib;
  sib.scale = 0;
  u8 mod = 0;
  s64 disp = 0;
  u8 disp_size = 0;

  if (addr1 == RSP) {
    sib.index = addr2_id;
    sib.base = addr1_id;
  } else {
    sib.index = addr1_id;
    sib.base = addr2_id;
  }

  // Fix RBP/R13 (base=5) with mod=0: means [disp32] not [base+index]
  // Use mod=1 with disp8=0 instead
  if (sib.base == 5 && mod == 0) {
    mod = 1;
    disp = 0;
    disp_size = 1;
  }

  instr.add_sse_subinstr(0, 0x0F, 0x29, 0, val_id, 4, mod, false,
                         disp_size > 0, disp, disp_size, false, 0, 0, true, sib(), true, false);
  if (addr1_ext || addr2_ext || (val_id >= 8)) {
    bool rex_b = addr2_ext;
    bool rex_r = val_id >= 8;
    bool rex_x = addr1_ext;
    if (rex_b || rex_r || rex_x) {
      instr.sub_instrs[instr.sub_instr_count - 1].m_rex = REX(false, rex_r, rex_x, rex_b)();
      instr.sub_instrs[instr.sub_instr_count - 1].m_flags |= InstructionX86::kSetRex;
    }
  }
  return instr;
}

InstructionX86 storevf_gpr64_plus_gpr64_plus_s8(Register value,
                                                Register addr1,
                                                Register addr2,
                                                s64 offset) {
  ASSERT(value.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT8_MIN && offset <= INT8_MAX);

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 val_id = value.hw_id(instr_set);
  u8 addr1_id = addr1.hw_id(instr_set);
  u8 addr2_id = addr2.hw_id(instr_set);
  bool addr1_ext = addr1_id >= 8;
  bool addr2_ext = addr2_id >= 8;
  if (addr1_ext) addr1_id -= 8;
  if (addr2_ext) addr2_id -= 8;

  SIB sib;
  sib.scale = 0;
  u8 mod = 1;
  s64 disp = offset;
  u8 disp_size = 1;

  if (addr1 == RSP) {
    sib.index = addr2_id;
    sib.base = addr1_id;
  } else {
    sib.index = addr1_id;
    sib.base = addr2_id;
  }

  instr.add_sse_subinstr(0, 0x0F, 0x29, 0, val_id, 4, mod, false,
                         true, offset, 1, false, 0, 0, true, sib(), true, false);
  if (addr1_ext || addr2_ext || (val_id >= 8)) {
    bool rex_b = addr2_ext;
    bool rex_r = val_id >= 8;
    bool rex_x = addr1_ext;
    if (rex_b || rex_r || rex_x) {
      instr.sub_instrs[instr.sub_instr_count - 1].m_rex = REX(false, rex_r, rex_x, rex_b)();
      instr.sub_instrs[instr.sub_instr_count - 1].m_flags |= InstructionX86::kSetRex;
    }
  }
  return instr;
}

InstructionX86 storevf_gpr64_plus_gpr64_plus_s32(Register value,
                                                 Register addr1,
                                                 Register addr2,
                                                 s64 offset) {
  ASSERT(value.is_xmm(instr_set));
  ASSERT(addr1.is_gpr(instr_set));
  ASSERT(addr2.is_gpr(instr_set));
  ASSERT(addr1 != addr2);
  ASSERT(addr1 != RSP);
  ASSERT(addr2 != RSP);
  ASSERT(offset >= INT32_MIN && offset <= INT32_MAX);

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 val_id = value.hw_id(instr_set);
  u8 addr1_id = addr1.hw_id(instr_set);
  u8 addr2_id = addr2.hw_id(instr_set);
  bool addr1_ext = addr1_id >= 8;
  bool addr2_ext = addr2_id >= 8;
  if (addr1_ext) addr1_id -= 8;
  if (addr2_ext) addr2_id -= 8;

  SIB sib;
  sib.scale = 0;
  if (addr1 == RSP) {
    sib.index = addr2_id;
    sib.base = addr1_id;
  } else {
    sib.index = addr1_id;
    sib.base = addr2_id;
  }

  instr.add_sse_subinstr(0, 0x0F, 0x29, 0, val_id, 4, 2, false,
                         true, offset, 4, false, 0, 0, true, sib(), true, false);
  if (addr1_ext || addr2_ext || (val_id >= 8)) {
    bool rex_b = addr2_ext;
    bool rex_r = val_id >= 8;
    bool rex_x = addr1_ext;
    if (rex_b || rex_r || rex_x) {
      instr.sub_instrs[instr.sub_instr_count - 1].m_rex = REX(false, rex_r, rex_x, rex_b)();
      instr.sub_instrs[instr.sub_instr_count - 1].m_flags |= InstructionX86::kSetRex;
    }
  }
  return instr;
}

InstructionX86 store_goal_vf(Register addr, Register value, Register off, s64 offset) {
  if (offset == 0) {
    return storevf_gpr64_plus_gpr64(value, addr, off);
  } else if (offset >= INT8_MIN && offset <= INT8_MAX) {
    return storevf_gpr64_plus_gpr64_plus_s8(value, addr, off, offset);
  } else if (offset >= INT32_MIN && offset <= INT32_MAX) {
    return storevf_gpr64_plus_gpr64_plus_s32(value, addr, off, offset);
  }
  ASSERT(false);
  return {0};
}

// SSE Legacy: MOVAPS RIP-relative - 0F 28 /r with RIP addressing
InstructionX86 loadvf_rip_plus_s32(Register dest, s64 offset) {
  ASSERT(dest.is_xmm(instr_set));
  ASSERT(offset >= INT32_MIN);
  ASSERT(offset <= INT32_MAX);

  InstructionX86 instr(0x0F);
  instr.set_op2(0x28);
  instr.set_modrm_and_rex_for_rip_plus_s32(dest.hw_id(instr_set), offset, false);
  return instr;
}

// SSE Legacy: BLENDPS - 66 0F 3A 0C /r ib (NOT commutative!)
InstructionX86 blend_vf(Register dst, Register src1, Register src2, u8 mask) {
  ASSERT(!(mask & 0b11110000));
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  // blendps is NOT commutative: dst = blend(src1, src2, mask)
  instr.make_sse_3op(0x0C, 0x66, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), false, true, 0, true, mask);
  return instr;
}

// SSE Legacy: SHUFPS - 0F C6 /r ib (2-byte opcode, NOT 3-byte!)
InstructionX86 swizzle_vf(Register dst, Register src, u8 controlBytes) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    // Direct: shufps dst, dst, imm
    instr.add_sse_subinstr(0, 0x0F, 0xC6, 0, dst_id, src_id, 3, false,
                           false, 0, 0, true, controlBytes, 1, false, 0, true, false);
  } else {
    // Need movaps dst, src first, then shufps dst, dst, imm
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0, 0x0F, 0xC6, 0, dst_id, dst_id, 3, false,
                           false, 0, 0, true, controlBytes, 1, false, 0, true, false);
  }
  return instr;
}

InstructionX86 shuffle_vf(Register dst, Register src, u8 dx, u8 dy, u8 dz, u8 dw) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));
  ASSERT(dx < 4);
  ASSERT(dy < 4);
  ASSERT(dz < 4);
  ASSERT(dw < 4);
  u8 imm = dx + (dy << 2) + (dz << 4) + (dw << 6);
  return swizzle_vf(dst, src, imm);
}

InstructionX86 splat_vf(Register dst, Register src, Register::VF_ELEMENT element) {
  switch (element) {
    case Register::VF_ELEMENT::X:
      return swizzle_vf(dst, src, 0b00000000);
      break;
    case Register::VF_ELEMENT::Y:
      return swizzle_vf(dst, src, 0b01010101);
      break;
    case Register::VF_ELEMENT::Z:
      return swizzle_vf(dst, src, 0b10101010);
      break;
    case Register::VF_ELEMENT::W:
      return swizzle_vf(dst, src, 0b11111111);
      break;
    default:
      ASSERT(false);
      return {0};
  }
}

// SSE Legacy: XORPS - 0F 57 /r (commutative)
InstructionX86 xor_vf(Register dst, Register src1, Register src2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x57, 0, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: SUBPS - 0F 5C /r (NOT commutative)
InstructionX86 sub_vf(Register dst, Register src1, Register src2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x5C, 0, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: ADDPS - 0F 58 /r (commutative)
InstructionX86 add_vf(Register dst, Register src1, Register src2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x58, 0, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: MULPS - 0F 59 /r (commutative)
InstructionX86 mul_vf(Register dst, Register src1, Register src2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x59, 0, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: MAXPS - 0F 5F /r (commutative)
InstructionX86 max_vf(Register dst, Register src1, Register src2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x5F, 0, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: MINPS - 0F 5D /r (commutative)
InstructionX86 min_vf(Register dst, Register src1, Register src2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x5D, 0, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: DIVPS - 0F 5E /r (NOT commutative)
InstructionX86 div_vf(Register dst, Register src1, Register src2) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));
  ASSERT(src2.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x5E, 0, dst.hw_id(instr_set), src1.hw_id(instr_set), src2.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: SQRTPS - 0F 51 /r (1-operand)
InstructionX86 sqrt_vf(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    // Direct: sqrtps dst, src
    instr.add_sse_subinstr(0, 0x0F, 0x51, 0, dst_id, src_id, 3, false);
  } else {
    // movaps dst, src; sqrtps dst, dst
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0, 0x0F, 0x51, 0, dst_id, dst_id, 3, false);
  }
  return instr;
}

// SSE Legacy: CVTDQ2PS - 0F 5B /r (1-operand)
InstructionX86 itof_vf(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    // Direct: cvtdq2ps dst, src
    instr.add_sse_subinstr(0, 0x0F, 0x5B, 0, dst_id, src_id, 3, false);
  } else {
    // movaps dst, src; cvtdq2ps dst, dst
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0, 0x0F, 0x5B, 0, dst_id, dst_id, 3, false);
  }
  return instr;
}

// SSE Legacy: CVTPS2DQ (truncate) - F3 0F 5B /r (1-operand)
InstructionX86 ftoi_vf(Register dst, Register src) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    // Direct: cvttps2dq dst, src
    instr.add_sse_subinstr(0xF3, 0x0F, 0x5B, 0, dst_id, src_id, 3, false);
  } else {
    // movaps dst, src; cvttps2dq dst, dst
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0xF3, 0x0F, 0x5B, 0, dst_id, dst_id, 3, false);
  }
  return instr;
}

// SSE Legacy: PSRAD - 66 0F 72 /4 ib (1-operand with imm)
InstructionX86 pw_sra(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    // Direct: psrad dst, imm
    instr.add_sse_subinstr(0x66, 0x0F, 0x72, 0, 4, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    // movaps dst, src; psrad dst, imm
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0x66, 0x0F, 0x72, 0, 4, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PSRLD - 66 0F 72 /2 ib (1-operand with imm)
InstructionX86 pw_srl(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0x66, 0x0F, 0x72, 0, 2, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0x66, 0x0F, 0x72, 0, 2, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PSRLW - 66 0F 71 /2 ib (1-operand with imm)
InstructionX86 ph_srl(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0x66, 0x0F, 0x71, 0, 2, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0x66, 0x0F, 0x71, 0, 2, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PSLLD - 66 0F 72 /6 ib (1-operand with imm)
InstructionX86 pw_sll(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0x66, 0x0F, 0x72, 0, 6, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0x66, 0x0F, 0x72, 0, 6, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PSLLW - 66 0F 71 /6 ib (1-operand with imm)
InstructionX86 ph_sll(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0x66, 0x0F, 0x71, 0, 6, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0x66, 0x0F, 0x71, 0, 6, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PADDB - 66 0F FC /r (commutative)
InstructionX86 parallel_add_byte(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0xFC, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: POR - 66 0F EB /r (commutative)
InstructionX86 parallel_bitwise_or(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0xEB, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: PXOR - 66 0F EF /r (commutative)
InstructionX86 parallel_bitwise_xor(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0xEF, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: PAND - 66 0F DB /r (commutative)
InstructionX86 parallel_bitwise_and(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0xDB, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: PUNPCKHBW - 66 0F 68 /r
InstructionX86 pextub_swapped(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x68, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PUNPCKHWD - 66 0F 69 /r
InstructionX86 pextuh_swapped(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x69, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PUNPCKHDQ - 66 0F 6A /r
InstructionX86 pextuw_swapped(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x6A, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PUNPCKLBW - 66 0F 60 /r
InstructionX86 pextlb_swapped(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x60, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PUNPCKLWD - 66 0F 61 /r
InstructionX86 pextlh_swapped(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x61, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PUNPCKLDQ - 66 0F 62 /r
InstructionX86 pextlw_swapped(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x62, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PCMPEQB - 66 0F 74 /r (commutative)
InstructionX86 parallel_compare_e_b(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x74, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: PCMPEQW - 66 0F 75 /r (commutative)
InstructionX86 parallel_compare_e_h(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x75, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: PCMPEQD - 66 0F 76 /r (commutative)
InstructionX86 parallel_compare_e_w(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x76, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), true);
  return instr;
}

// SSE Legacy: PCMPGTB - 66 0F 64 /r (NOT commutative)
InstructionX86 parallel_compare_gt_b(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x64, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PCMPGTW - 66 0F 65 /r (NOT commutative)
InstructionX86 parallel_compare_gt_h(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x65, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PCMPGTD - 66 0F 66 /r (NOT commutative)
InstructionX86 parallel_compare_gt_w(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x66, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PUNPCKLQDQ - 66 0F 6C /r
InstructionX86 vpunpcklqdq(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x6C, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

InstructionX86 pcpyld_swapped(Register dst, Register src0, Register src1) {
  return vpunpcklqdq(dst, src0, src1);
}

// SSE Legacy: PUNPCKHQDQ - 66 0F 6D /r
InstructionX86 pcpyud(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x6D, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PSUBD - 66 0F FA /r (NOT commutative)
InstructionX86 vpsubd(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0xFA, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}

// SSE Legacy: PSRLDQ - 66 0F 73 /3 ib (1-operand with imm)
InstructionX86 vpsrldq(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0x66, 0x0F, 0x73, 0, 3, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0x66, 0x0F, 0x73, 0, 3, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PSLLDQ - 66 0F 73 /7 ib (1-operand with imm)
InstructionX86 vpslldq(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0x66, 0x0F, 0x73, 0, 7, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0x66, 0x0F, 0x73, 0, 7, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PSHUFLW - F2 0F 70 /r ib (1-operand with imm)
InstructionX86 vpshuflw(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0xF2, 0x0F, 0x70, 0, dst_id, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0xF2, 0x0F, 0x70, 0, dst_id, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PSHUFHW - F3 0F 70 /r ib (1-operand with imm)
InstructionX86 vpshufhw(Register dst, Register src, u8 imm) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src.is_xmm(instr_set));

  InstructionX86 instr;
  instr.sub_instr_count = 0;
  u8 dst_id = dst.hw_id(instr_set);
  u8 src_id = src.hw_id(instr_set);

  if (dst == src) {
    instr.add_sse_subinstr(0xF3, 0x0F, 0x70, 0, dst_id, src_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  } else {
    instr.add_sse_subinstr(0, 0x0F, 0x28, 0, dst_id, src_id, 3, false);
    instr.add_sse_subinstr(0xF3, 0x0F, 0x70, 0, dst_id, dst_id, 3, false,
                           false, 0, 0, true, imm, 1, false, 0, true, false);
  }
  return instr;
}

// SSE Legacy: PACKUSWB - 66 0F 67 /r
InstructionX86 vpackuswb(Register dst, Register src0, Register src1) {
  ASSERT(dst.is_xmm(instr_set));
  ASSERT(src0.is_xmm(instr_set));
  ASSERT(src1.is_xmm(instr_set));

  InstructionX86 instr;
  instr.make_sse_3op(0x67, 0x66, dst.hw_id(instr_set), src0.hw_id(instr_set), src1.hw_id(instr_set), false);
  return instr;
}
}  // namespace X86
}  // namespace IGen
}  // namespace emitter
