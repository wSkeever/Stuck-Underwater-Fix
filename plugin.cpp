#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"

#include <xbyak/xbyak.h>

namespace StuckUnderwater {
    static void InstallUnderwaterFix() {
        if (REL::Module::IsVR()) {
            SKSE::log::warn("VR has fixed this bug. Skip patch.");
            return;
        }

        REL::Relocation<std::uintptr_t> hookTarget{RELOCATION_ID(31312, 32096), REL::Relocate(0xC4, 0x191)};

        struct Patch : Xbyak::CodeGenerator {
            Patch(std::uintptr_t a_target) {
                Xbyak::Label retLabel;

                mov(ecx, dword[r14 + 0x24]);
                cmp(ecx, 2);
                je(retLabel);

                cmp(ecx, 1);
                jne(retLabel);

                mov(ecx, dword[rsi + 0x2C]);
                and_(ecx, 0x7F);
                cmp(ecx, static_cast<std::uint32_t>(RE::COL_LAYER::kCameraSphere));

                L(retLabel);
                jmp(ptr[rip]);
                dq(a_target + 0x5);
            }
        };
        Patch patch{hookTarget.address()};
        patch.ready();

        SKSE::AllocTrampoline(patch.getSize() + 14);
        auto& trampoline = SKSE::GetTrampoline();
        trampoline.write_branch<5>(hookTarget.address(), trampoline.allocate(patch));
        SKSE::log::info("Hooks installed.");
    }

    SKSEPluginLoad(const SKSE::LoadInterface* skse) {
        SKSE::Init(skse);
        InstallUnderwaterFix();
        return true;
    }
}
