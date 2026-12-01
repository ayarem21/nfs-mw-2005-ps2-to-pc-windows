#ifndef PS2_VU1_JIT_H
#define PS2_VU1_JIT_H

#if defined(_WIN32) && (defined(_M_X64) || defined(__x86_64__))

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "ps2_vu1_detail.h"
#include "runtime/ps2_vu1.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <unordered_map>
#include <vector>

namespace vu1_jit
{

// NFSMW-Port: Context passed in RCX to each x86-64 JIT-compiled VU1 basic block.
struct JitContext
{
    VU1State *state;        // +0
    uint8_t *vuData;        // +8
    uint32_t dataMask;      // +16
    uint32_t exitPc;        // +20
    VU1Interpreter *interp; // +24
    uint64_t cycle;         // +32
    uint32_t lastMac;       // +40
    uint32_t lastStatus;    // +44
    uint32_t stickyStatus;  // +48
    uint32_t hasFlagUpdate; // +52
    uint32_t pendingQDi;    // +56
    float pendingQVal;      // +60
    uint8_t hasPendingQ;    // +64
    uint8_t programEnded;   // +65
    uint8_t haltAfterDelay; // +66
    uint8_t pendingHaltD;   // +67
    uint8_t pendingHaltT;   // +68
    uint8_t pad[3];
    float tempVf[4];        // +72
    uint32_t tempWords[4];  // +88
    float oldTailVf[4];     // +104
};

using JitBlockFn = void (*)(JitContext *ctx);

// Minimal x86-64 machine code emitter (Windows x64 ABI).
class X64Emitter
{
public:
    explicit X64Emitter(uint8_t *buf, size_t capacity)
        : m_buf(buf), m_cap(capacity) {}

    size_t size() const { return m_pos; }
    bool overflowed() const { return m_overflow; }
    uint8_t *code() const { return m_buf; }

    void emit8(uint8_t v)
    {
        if (m_pos < m_cap)
            m_buf[m_pos++] = v;
        else
            m_overflow = true;
    }
    void emit16(uint16_t v)
    {
        emit8(static_cast<uint8_t>(v & 0xFFu));
        emit8(static_cast<uint8_t>((v >> 8) & 0xFFu));
    }
    void emit32(uint32_t v)
    {
        emit8(static_cast<uint8_t>(v & 0xFFu));
        emit8(static_cast<uint8_t>((v >> 8) & 0xFFu));
        emit8(static_cast<uint8_t>((v >> 16) & 0xFFu));
        emit8(static_cast<uint8_t>((v >> 24) & 0xFFu));
    }
    void emit64(uint64_t v)
    {
        emit32(static_cast<uint32_t>(v & 0xFFFFFFFFull));
        emit32(static_cast<uint32_t>(v >> 32));
    }

    enum Reg : uint8_t
    {
        RAX = 0, RCX = 1, RDX = 2, RBX = 3,
        RSP = 4, RBP = 5, RSI = 6, RDI = 7,
        R8 = 8, R9 = 9, R10 = 10, R11 = 11,
        R12 = 12, R13 = 13, R14 = 14, R15 = 15,
        EAX = 0, ECX = 1, EDX = 2, EBX = 3,
        ESP = 4, EBP = 5, ESI = 6, EDI = 7
    };

    void rex(bool w, uint8_t reg, uint8_t rm, uint8_t idx = 0)
    {
        uint8_t b = 0x40u;
        if (w) b |= 0x08u;
        if (reg >= 8) b |= 0x04u;
        if (idx >= 8) b |= 0x02u;
        if (rm >= 8) b |= 0x01u;
        if (b != 0x40u)
            emit8(b);
    }

    void emitModRmDisp32(uint8_t regField, uint8_t baseReg, int32_t disp)
    {
        const uint8_t r = regField & 7u;
        const uint8_t b = baseReg & 7u;
        if (disp == 0 && b != 5u)
        {
            emit8(static_cast<uint8_t>((r << 3) | b));
            if (b == 4u)
                emit8(0x24u);
        }
        else if (disp >= -128 && disp <= 127)
        {
            emit8(static_cast<uint8_t>(0x40u | (r << 3) | b));
            if (b == 4u)
                emit8(0x24u);
            emit8(static_cast<uint8_t>(static_cast<int8_t>(disp)));
        }
        else
        {
            emit8(static_cast<uint8_t>(0x80u | (r << 3) | b));
            if (b == 4u)
                emit8(0x24u);
            emit32(static_cast<uint32_t>(disp));
        }
    }

    void push(Reg r)
    {
        if (r >= 8) emit8(0x41u);
        emit8(static_cast<uint8_t>(0x50u + (r & 7u)));
    }
    void pop(Reg r)
    {
        if (r >= 8) emit8(0x41u);
        emit8(static_cast<uint8_t>(0x58u + (r & 7u)));
    }
    void ret() { emit8(0xC3u); }

    void subRspImm8(int8_t imm)
    {
        emit8(0x48u); emit8(0x83u); emit8(0xECu); emit8(static_cast<uint8_t>(imm));
    }
    void addRspImm8(int8_t imm)
    {
        emit8(0x48u); emit8(0x83u); emit8(0xC4u); emit8(static_cast<uint8_t>(imm));
    }

    void movReg64Imm64(Reg dst, uint64_t imm)
    {
        rex(true, 0, dst);
        emit8(static_cast<uint8_t>(0xB8u + (dst & 7u)));
        emit64(imm);
    }
    void movReg32Imm32(Reg dst, uint32_t imm)
    {
        if (dst >= 8) emit8(0x41u);
        emit8(static_cast<uint8_t>(0xB8u + (dst & 7u)));
        emit32(imm);
    }
    void movReg64Reg64(Reg dst, Reg src)
    {
        rex(true, src, dst);
        emit8(0x89u);
        emit8(static_cast<uint8_t>(0xC0u | ((src & 7u) << 3) | (dst & 7u)));
    }
    void movReg32Reg32(Reg dst, Reg src)
    {
        rex(false, src, dst);
        emit8(0x89u);
        emit8(static_cast<uint8_t>(0xC0u | ((src & 7u) << 3) | (dst & 7u)));
    }
    void movReg64MemDisp(Reg dst, Reg base, int32_t disp)
    {
        rex(true, dst, base);
        emit8(0x8Bu);
        emitModRmDisp32(dst, base, disp);
    }
    void movMemDispReg64(Reg base, int32_t disp, Reg src)
    {
        rex(true, src, base);
        emit8(0x89u);
        emitModRmDisp32(src, base, disp);
    }
    void movReg32MemDisp(Reg dst, Reg base, int32_t disp)
    {
        rex(false, dst, base);
        emit8(0x8Bu);
        emitModRmDisp32(dst, base, disp);
    }
    void movMemDispReg32(Reg base, int32_t disp, Reg src)
    {
        rex(false, src, base);
        emit8(0x89u);
        emitModRmDisp32(src, base, disp);
    }
    void movMemDispImm32(Reg base, int32_t disp, uint32_t imm)
    {
        rex(false, 0, base);
        emit8(0xC7u);
        emitModRmDisp32(0, base, disp);
        emit32(imm);
    }
    void movMemDispImm8(Reg base, int32_t disp, uint8_t imm)
    {
        rex(false, 0, base);
        emit8(0xC6u);
        emitModRmDisp32(0, base, disp);
        emit8(imm);
    }
    void movsx16Reg32MemDisp(Reg dst, Reg base, int32_t disp)
    {
        rex(false, dst, base);
        emit8(0x0Fu); emit8(0xBFu);
        emitModRmDisp32(dst, base, disp);
    }
    void movsxReg32Reg16(Reg dst, Reg src)
    {
        rex(false, dst, src);
        emit8(0x0Fu); emit8(0xBFu);
        emit8(static_cast<uint8_t>(0xC0u | ((dst & 7u) << 3) | (src & 7u)));
    }
    void movzx16Reg32MemDisp(Reg dst, Reg base, int32_t disp)
    {
        rex(false, dst, base);
        emit8(0x0Fu); emit8(0xB7u);
        emitModRmDisp32(dst, base, disp);
    }
    void movMemDispReg16(Reg base, int32_t disp, Reg src)
    {
        emit8(0x66u);
        rex(false, src, base);
        emit8(0x89u);
        emitModRmDisp32(src, base, disp);
    }
    void movMemDispImm16(Reg base, int32_t disp, uint16_t imm)
    {
        emit8(0x66u);
        rex(false, 0, base);
        emit8(0xC7u);
        emitModRmDisp32(0, base, disp);
        emit16(imm);
    }

    void leaReg64MemDisp(Reg dst, Reg base, int32_t disp)
    {
        rex(true, dst, base);
        emit8(0x8Du);
        emitModRmDisp32(dst, base, disp);
    }

    void addReg32Imm32(Reg dst, int32_t imm)
    {
        rex(false, 0, dst);
        if (imm >= -128 && imm <= 127)
        {
            emit8(0x83u);
            emit8(static_cast<uint8_t>(0xC0u | (dst & 7u)));
            emit8(static_cast<uint8_t>(static_cast<int8_t>(imm)));
        }
        else
        {
            emit8(0x81u);
            emit8(static_cast<uint8_t>(0xC0u | (dst & 7u)));
            emit32(static_cast<uint32_t>(imm));
        }
    }
    void addReg32Reg32(Reg dst, Reg src)
    {
        rex(false, src, dst);
        emit8(0x01u);
        emit8(static_cast<uint8_t>(0xC0u | ((src & 7u) << 3) | (dst & 7u)));
    }
    void subReg32Reg32(Reg dst, Reg src)
    {
        rex(false, src, dst);
        emit8(0x29u);
        emit8(static_cast<uint8_t>(0xC0u | ((src & 7u) << 3) | (dst & 7u)));
    }
    void andReg32Reg32(Reg dst, Reg src)
    {
        rex(false, src, dst);
        emit8(0x21u);
        emit8(static_cast<uint8_t>(0xC0u | ((src & 7u) << 3) | (dst & 7u)));
    }
    void orReg32Reg32(Reg dst, Reg src)
    {
        rex(false, src, dst);
        emit8(0x09u);
        emit8(static_cast<uint8_t>(0xC0u | ((src & 7u) << 3) | (dst & 7u)));
    }
    void andReg32Imm32(Reg dst, uint32_t imm)
    {
        rex(false, 0, dst);
        emit8(0x81u);
        emit8(static_cast<uint8_t>(0xE0u | (dst & 7u)));
        emit32(imm);
    }
    void shlReg32Imm8(Reg dst, uint8_t shift)
    {
        rex(false, 0, dst);
        emit8(0xC1u);
        emit8(static_cast<uint8_t>(0xE0u | (dst & 7u)));
        emit8(shift);
    }
    void cmpReg32Reg32(Reg a, Reg b)
    {
        rex(false, b, a);
        emit8(0x39u);
        emit8(static_cast<uint8_t>(0xC0u | ((b & 7u) << 3) | (a & 7u)));
    }
    void cmpReg32Imm32(Reg a, int32_t imm)
    {
        rex(false, 0, a);
        if (imm >= -128 && imm <= 127)
        {
            emit8(0x83u);
            emit8(static_cast<uint8_t>(0xF8u | (a & 7u)));
            emit8(static_cast<uint8_t>(static_cast<int8_t>(imm)));
        }
        else
        {
            emit8(0x81u);
            emit8(static_cast<uint8_t>(0xF8u | (a & 7u)));
            emit32(static_cast<uint32_t>(imm));
        }
    }
    void testReg16Reg16(Reg a, Reg b)
    {
        emit8(0x66u);
        rex(false, b, a);
        emit8(0x85u);
        emit8(static_cast<uint8_t>(0xC0u | ((b & 7u) << 3) | (a & 7u)));
    }
    void testReg32Imm32(Reg a, uint32_t imm)
    {
        rex(false, 0, a);
        emit8(0xF7u);
        emit8(static_cast<uint8_t>(0xC0u | (a & 7u)));
        emit32(imm);
    }

    // SSE2 (XMM0..XMM7)
    void movupsXmmMemDisp(uint8_t xmm, Reg base, int32_t disp)
    {
        rex(false, xmm, base);
        emit8(0x0Fu); emit8(0x10u);
        emitModRmDisp32(xmm, base, disp);
    }
    void movupsMemDispXmm(Reg base, int32_t disp, uint8_t xmm)
    {
        rex(false, xmm, base);
        emit8(0x0Fu); emit8(0x11u);
        emitModRmDisp32(xmm, base, disp);
    }
    void movupsXmmMemBaseIdx(uint8_t xmm, Reg base, Reg idx)
    {
        rex(false, xmm, base, idx);
        emit8(0x0Fu); emit8(0x10u);
        emit8(static_cast<uint8_t>(0x04u | ((xmm & 7u) << 3)));
        emit8(static_cast<uint8_t>(((idx & 7u) << 3) | (base & 7u)));
    }
    void movupsMemBaseIdxXmm(Reg base, Reg idx, uint8_t xmm)
    {
        rex(false, xmm, base, idx);
        emit8(0x0Fu); emit8(0x11u);
        emit8(static_cast<uint8_t>(0x04u | ((xmm & 7u) << 3)));
        emit8(static_cast<uint8_t>(((idx & 7u) << 3) | (base & 7u)));
    }
    void movReg32MemBaseIdxDisp(Reg dst, Reg base, Reg idx, int32_t disp)
    {
        rex(false, dst, base, idx);
        emit8(0x8Bu);
        emit8(static_cast<uint8_t>(0x84u | ((dst & 7u) << 3)));
        emit8(static_cast<uint8_t>(((idx & 7u) << 3) | (base & 7u)));
        emit32(static_cast<uint32_t>(disp));
    }
    void movMemBaseIdxDispReg32(Reg base, Reg idx, int32_t disp, Reg src)
    {
        rex(false, src, base, idx);
        emit8(0x89u);
        emit8(static_cast<uint8_t>(0x84u | ((src & 7u) << 3)));
        emit8(static_cast<uint8_t>(((idx & 7u) << 3) | (base & 7u)));
        emit32(static_cast<uint32_t>(disp));
    }
    void shufps(uint8_t dst, uint8_t src, uint8_t imm8)
    {
        rex(false, dst, src);
        emit8(0x0Fu); emit8(0xC6u);
        emit8(static_cast<uint8_t>(0xC0u | ((dst & 7u) << 3) | (src & 7u)));
        emit8(imm8);
    }

    enum Cond : uint8_t
    {
        CC_E = 0x84,
        CC_NE = 0x85,
        CC_L = 0x8C,
        CC_GE = 0x8D,
        CC_LE = 0x8E,
        CC_G = 0x8F
    };
    size_t jmpRel32Placeholder()
    {
        emit8(0xE9u);
        const size_t p = m_pos;
        emit32(0u);
        return p;
    }
    size_t jccRel32Placeholder(Cond cc)
    {
        emit8(0x0Fu);
        emit8(cc);
        const size_t p = m_pos;
        emit32(0u);
        return p;
    }
    void patchRel32(size_t patchPos)
    {
        const int32_t rel = static_cast<int32_t>(m_pos - (patchPos + 4u));
        std::memcpy(m_buf + patchPos, &rel, 4);
    }

    void callAbs64(uint64_t fnAddr)
    {
        movReg64Imm64(RAX, fnAddr);
        emit8(0xFFu);
        emit8(0xD0u);
    }

private:
    uint8_t *m_buf;
    size_t m_cap;
    size_t m_pos = 0;
    bool m_overflow = false;
};

struct CompiledBlock
{
    JitBlockFn fn = nullptr;
    uint32_t cycles = 0u;
    uint32_t pairCount = 0u;
    uint64_t codeGen = UINT64_MAX;
    const uint8_t *vuCode = nullptr;
    uint32_t codeSize = 0u;
    bool valid = false;
    bool failed = false;
    bool endedByEbit = false;
    uint16_t firstVfRead[32]{};
    uint16_t firstVfWrite[32]{};
    uint16_t firstViRead[16]{};
    uint16_t firstViWrite[16]{};
    uint16_t firstAccRead = 0xFFFFu;
    uint16_t firstFlagRead = 0xFFFFu;
    uint16_t firstQRead = 0xFFFFu;
    uint16_t firstPRead = 0xFFFFu;
};

class JitCodePool
{
public:
    JitCodePool()
    {
        constexpr size_t kPoolSize = 4u * 1024u * 1024u;
        m_base = static_cast<uint8_t *>(
            VirtualAlloc(nullptr, kPoolSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        if (m_base)
            m_capacity = kPoolSize;
    }
    ~JitCodePool()
    {
        if (m_base)
            VirtualFree(m_base, 0, MEM_RELEASE);
    }
    JitCodePool(const JitCodePool &) = delete;
    JitCodePool &operator=(const JitCodePool &) = delete;

    uint8_t *allocCursor(size_t &avail)
    {
        m_used = (m_used + 15u) & ~size_t(15u);
        if (!m_base || m_used >= m_capacity)
        {
            avail = 0;
            return nullptr;
        }
        avail = m_capacity - m_used;
        return m_base + m_used;
    }
    void commit(size_t bytes)
    {
        m_used += bytes;
    }
    void reset()
    {
        m_used = 0u;
    }

private:
    uint8_t *m_base = nullptr;
    size_t m_capacity = 0u;
    size_t m_used = 0u;
};

} // namespace vu1_jit

#endif
#endif
