#!/usr/bin/env python3
"""Shape families: uncited functions whose bodies are identical up to their constants and callees (allocator instances, virtual-call thunks, guarded
field tests ...). Each family has one hand-written interpreter in src/Engine/RShapes.c; this writes the member tables src/Engine/RShapeTable.c with each member's
constants and callees in order of appearance."""

import glob, os, re
from collections import defaultdict

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
D = os.path.join(root, "analysis/decomp/KidPix3D-i386/")

FAMILIES = [  # (name, normalised body text of the function after its signature)
    ("ALLOC_MUL", "{ if (N < param_2) { param_2 = std::__throw_bad_alloc(); } operator_new(param_2 * N); return; }"),
    ("ALLOC_SHIFT", "{ if (N < param_2) { param_2 = std::__throw_bad_alloc(); } operator_new(param_2 << N); return; }"),
    ("VCALL", "{ (**(code **)(*param_1 + N))(); return; }"),
    ("VCALL_GUARDED", "{ if (param_1 != (int *)N) { (**(code **)(*param_1 + N))(); return; } return; }"),
    ("VCALL2", "{ (**(code **)(**(int **)(param_1 + N) + N))(); return; }"),
    ("VCALL_SELF_RET", "{ (**(code **)(*param_1 + N))(param_1); return N; }"),
    ("FIELD_NE", "{ return *(int *)(param_1 + N) != N; }"),
    ("FIELD_GUARD_CALL", "{ if (*(int *)(param_1 + N) != N) { F(); return; } return; }"),
    ("CALL_FIELD_THEN_CALL", "{ F(param_1,*(undefined4 *)(param_1 + N)); F(); return; }"),
    ("DELETE_THEN_CALL", "{ if ((void *)*param_1 != (void *)N) { operator_delete((void *)*param_1); } F(); return; }"),
    ("BASE_THEN_VCALL", "{ F(param_1,param_2,param_3,param_4); (**(code **)(*param_1 + N))(); return; }"),
    ("CONST_ID", "{ return (id)N; }"),
    ("RET_ONE", "{ return '\\x01'; }"),
    ("RET_SELF", "{ return self; }"),
    ("VCALL_P3", "{ (**(code **)(*param_3 + N))(); return; }"),
    (
        "VCALL_P2_GUARDED",
        "{ if (param_2 != (int *)N) { param_1 = param_2; (**(code **)(*param_2 + N))(); return; } return; }",
    ),
    ("CALL_THEN_CALL_RESULT", "{ undefined4 uVar1; uVar1 = F(); F(uVar1,param_1); return; }"),
    ("CALL_RET_CONST", "{ F(); return N; }"),
    ("STORE_SHORT_CALL", "{ *(undefined2 *)(param_1 + N) = N; F(); return; }"),
    ("FREE_IF_SET", "{ if ((void *)*param_1 != (void *)N) { operator_delete((void *)*param_1); return; } return; }"),
    ("DEREF2_SHORT", "{ return *(undefined2 *)(**(int **)(param_1 + N) + N); }"),
    ("CALL_FIELD", "{ F(*(undefined4 *)(param_1 + N)); return; }"),
    ("CALL_FIELD_RET16", "{ undefined2 uVar1; uVar1 = F(*(undefined4 *)(param_1 + N)); return uVar1; }"),
    ("DEREF_FIELD", "{ return *(undefined4 *)(*(int *)(param_1 + N) + N); }"),
    ("COPY_THEN_CALL", "{ *param_3 = *param_1; F(); return; }"),
    ("VCALL_THEN_VCALL", "{ (**(code **)(*param_1 + N))(param_1); (**(code **)(*param_1 + N))(); return; }"),
    ("DTOR_DELETE_P1", "{ if (param_1 != (void *)N) { F(param_1); operator_delete(param_1); return; } return; }"),
    ("DTOR_DELETE_P2", "{ if (param_2 != (void *)N) { F(param_2); operator_delete(param_2); return; } return; }"),
    ("VCALL_ARGS_RET", "{ (**(code **)(*param_1 + N))(param_1,N,N,N); return N; }"),
    ("FACTORY_INIT", "{ undefined4 uVar1; uVar1 = F(N); F(uVar1,param_1,param_2,param_3,param_4); return uVar1; }"),
    ("CALL_CALL_RET", "{ undefined4 uVar1; uVar1 = F(param_1,param_2,N); F(param_3,param_4,uVar1); return uVar1; }"),
    (
        "CALL_CALL_RET_CHAR",
        "{ undefined4 uVar1; uVar1 = F(param_1,param_2,N); F(param_3,param_4,uVar1,(char)uVar1); return uVar1; }",
    ),
    ("CALL_SX16", "{ short sVar1; sVar1 = F(param_1); return (int)sVar1; }"),
    ("VCALL_RET8", "{ undefined1 uVar1; uVar1 = (**(code **)(*param_1 + N))(param_1); return uVar1; }"),
    ("INDEX_ADDR", "{ return param_2 * N + *param_1; }"),
    ("CALL_DEREF", "{ undefined4 *puVar1; puVar1 = (undefined4 *)F(); return *puVar1; }"),
    ("CALL_RESULT_FIELD", "{ int iVar1; iVar1 = F(); return *(undefined4 *)(iVar1 + N); }"),
    ("CALL_THEN_CALL2", "{ undefined4 uVar1; uVar1 = F(); F(uVar1,param_1,param_2); return; }"),
    ("CALL_RET_CONST1", "{ F(param_1); return N; }"),
    ("VCALL_ARG", "{ (**(code **)(*param_1 + N))(param_1,N); return; }"),
    ("EQ_P3", "{ return param_3 == N; }"),
    (
        "DEREF_OR_DEFAULT",
        "{ undefined4 uVar1; uVar1 = N; if (*(int *)(param_1 + N) != N) { uVar1 = *(undefined4 *)(*(int *)(param_1 + N) + N); } return uVar1; }",
    ),
    ("P2_FIELD_EQ_CALL", "{ if (*(int *)(param_2 + N) == N) { F(); return; } return; }"),
    (
        "VCALL_RET_FIELD16",
        "{ int iVar1; iVar1 = param_1[N]; (**(code **)(*param_1 + N))(param_1); return (short)iVar1; }",
    ),
    ("FIRST_EQ_OR", "{ int iVar1; iVar1 = N; if (*param_1 == N) { iVar1 = param_1[N]; } return iVar1; }"),
    ("CALL_FIELD_RET8", "{ undefined1 uVar1; uVar1 = F(*(undefined4 *)(param_1 + N)); return uVar1; }"),
    ("CALL_THEN_VCALL", "{ int *piVar1; piVar1 = (int *)F(); (**(code **)(*piVar1 + N))(); return; }"),
    (
        "CALL_THEN_VCALL_ARG",
        "{ int *piVar1; piVar1 = (int *)F(); (**(code **)(*piVar1 + N))(piVar1,param_1); return; }",
    ),
    ("VBASE_CALL", "{ F((int)param_1 + *(int *)(*param_1 + -N),N); return; }"),
    ("CALL5_ADJ", "{ F(param_1,param_2 + -N,param_2 + -N,*(undefined4 *)(param_2 + -N),param_3); return; }"),
    ("PTR_DIFF_SHIFT", "{ return *param_1 - *param_2 >> N; }"),
    ("PTR_DIFF_MUL", "{ return (*param_1 - *param_2 >> N) * -N; }"),
    ("FIELD_MINUS", "{ return *(int *)(param_1 + N) + -N; }"),
    (
        "BYTE_MASK_VCALL",
        "{ if ((*(byte *)(param_1 + N) & N) != N) { (**(code **)(*param_1 + N))(param_1); } return N; }",
    ),
    ("CALL_FIELD_P2_RET_P1", "{ F(param_1,*(undefined4 *)(param_2 + N)); return param_1; }"),
    ("CALL_THEN_FIELD", "{ F(param_1,N,param_2); return *(undefined4 *)(param_1 + N); }"),
    ("DEREF2_SHORT_B", "{ return *(undefined2 *)(*(int *)(param_1 + N) + N); }"),
    ("FIELD_SHORT_EQ", "{ return *(short *)(param_1 + N) == N; }"),
    ("CALL3_RET_CONST", "{ F(param_1,param_2,param_3); return N; }"),
    ("CALL3_ROT_RET_P1", "{ F(param_2,param_3,param_1); return param_1; }"),
    ("CALL_CALL_RET_CONST", "{ undefined4 uVar1; uVar1 = F(param_1); F(uVar1,param_2); return N; }"),
    ("STORE_FUNC_ADDR", "{ *(code **)(param_1 + N) = F; return; }"),
    ("CALL_CONST_SX16", "{ short sVar1; sVar1 = F(N,N,param_2); return (int)sVar1; }"),
    ("CALL5_RET16", "{ undefined2 uVar1; uVar1 = F(param_1,param_2,(int)param_3,N,N); return uVar1; }"),
    (
        "GUARDED_VCALL2",
        "{ if (*(int **)(param_1 + N) != (int *)N) { (**(code **)(**(int **)(param_1 + N) + N))(); return; } return; }",
    ),
    (
        "VCALL_P3_DEFAULT",
        "{ undefined4 uVar1; uVar1 = N; if (param_3 != (int *)N) { uVar1 = (**(code **)(*param_3 + N))(param_3,param_1,param_2,param_3); } return uVar1; }",
    ),
    (
        "STORE_SHORT_CALL_VCALL",
        "{ int *piVar1; *(undefined2 *)(param_1 + N) = N; piVar1 = (int *)F(); (**(code **)(*piVar1 + N))(); return; }",
    ),
    (
        "VCALL_ARG_STORE_SHORT",
        "{ (**(code **)(*param_1 + N))(param_1,N); *(undefined2 *)((int)param_1 + N) = N; return; }",
    ),
    (
        "STORE_TWO_SHORTS_DEEP",
        "{ *(undefined2 *)(*(int *)(*(int *)(param_1 + N) + N) + N) = param_2; *(undefined2 *)(*(int *)(*(int *)(param_1 + N) + N) + N) = param_3; return; }",
    ),
    (
        "GUARD_VCALL_CLEAR_CALL",
        "{ int *piVar1; piVar1 = *(int **)(param_1 + N); if (piVar1 != (int *)N) { (**(code **)(*piVar1 + N))(piVar1); } *(undefined4 *)(param_1 + N) = N; F(); return; }",
    ),
    (
        "CALL_NULL_ELSE_VCALL",
        "{ int *piVar1; piVar1 = (int *)F(param_1); if (piVar1 == (int *)N) { F(); return; } (**(code **)(*piVar1 + N))(); return; }",
    ),
    ("STORE_P2_CALL", "{ *(undefined4 *)(param_1 + N) = param_2; F(); return; }"),
    ("LESS_FIELD_P2", "{ return *(uint *)(param_1 + N) < *(uint *)(param_2 + N); }"),
    ("LESS_DEREF", "{ return *param_1 < *param_2; }"),
    ("FIELDS_DIFFER", "{ return *(int *)(param_1 + N) != *(int *)(param_1 + N); }"),
    ("DEREF_FIELD_PTR", "{ return **(undefined4 **)(param_1 + N); }"),
    ("VBASE_OFFSET_PLUS", "{ return *(int *)(*param_1 + -N) + N; }"),
    ("RET_P1", "{ return param_1; }"),
    ("RET_CHAR", "{ return '\\N'; }"),
    ("INC_FIELD32", "{ *(int *)(param_1 + N) = *(int *)(param_1 + N) + N; return; }"),
    ("INC_FIELD16", "{ *(short *)(param_1 + N) = *(short *)(param_1 + N) + N; return; }"),
    ("CALL_THEN_STORE16", "{ F(param_1); *(undefined2 *)(param_1 + N) = N; return; }"),
    ("CALL_FIELD_P2", "{ F(*(undefined4 *)(param_1 + N),param_2); return; }"),
    ("CALL_TWO_FIELDS_P2", "{ F(*(undefined4 *)(param_1 + N),*(undefined4 *)(param_1 + N),param_2); return; }"),
    ("CALL_IF_P2", "{ if (param_2 != N) { param_1 = param_2; F(); return; } return; }"),
    ("CALL4_STORE_P3", "{ F(param_1,param_2,param_3,param_4); *(undefined4 *)(param_3 + N) = N; return; }"),
    (
        "CMP3_DEREF",
        "{ int iVar1; iVar1 = N; if (*param_2 != *param_1) { iVar1 = (-(uint)(*param_2 < *param_1) & N) - N; } return iVar1; }",
    ),
    ("VCALL_GUARDED_RET", "{ if (param_1 != (int *)N) { (**(code **)(*param_1 + N))(param_1); } return N; }"),
    (
        "VCALL_ZERO_TO_MINUS",
        "{ int iVar1; iVar1 = (**(code **)(*param_1 + N))(param_1); if (iVar1 == N) { iVar1 = -N; } return iVar1; }",
    ),
    ("CALL_IF_P1_ZERO_P2", "{ if (param_1 == N && param_2 != N) { F(param_2); } return N; }"),
    ("VBASE_BYTE_FIELD", "{ return *(undefined1 *)((int)param_1 + *(int *)(*param_1 + -N) + N); }"),
    (
        "STORE_BYTE_VBASE_CALL",
        "{ *(undefined1 *)(param_1 + N) = N; F((int)param_1 + *(int *)(*param_1 + -N),N); return; }",
    ),
    (
        "CLEAR_FIELD_CALL",
        "{ if (*(int *)(param_1 + N) != N) { F(*(int *)(param_1 + N)); *(undefined4 *)(param_1 + N) = N; } F(); return; }",
    ),
    ("CALL_RESULT_FIELD_NE", "{ int iVar1; iVar1 = F(); return *(int *)(iVar1 + N) != N; }"),
    (
        "CALL_USE_RELEASE",
        "{ undefined4 uVar1; undefined8 uVar2; uVar2 = F(param_1,param_2); uVar1 = F(uVar2); F(param_1,uVar2); return uVar1; }",
    ),
    (
        "CALL_ERASE_DIFF",
        "{ int iVar1; undefined8 uVar2; uVar2 = F(param_1,param_2); iVar1 = *(int *)(param_1 + N); F(param_1,uVar2); return iVar1 - *(int *)(param_1 + N); }",
    ),
    (
        "ALLOC_NODE_INIT",
        "{ undefined4 uVar1; undefined4 uVar2; uVar1 = F(param_1 + N,param_3,param_2); uVar2 = F(N); F(uVar2,uVar1); return uVar2; }",
    ),
    (
        "CALL_RESULT_CHAIN",
        "{ undefined4 uVar1; uVar1 = F(param_1); uVar1 = F(uVar1,param_2,param_3,param_3); F(param_1); return uVar1; }",
    ),
    (
        "ALLOC_CONSTRUCT_INIT",
        "{ int iVar1; undefined1 local_d; iVar1 = F(param_1,N,N); F(&local_d,param_1); F(&local_d,iVar1 + N,param_2); F(&local_d); return iVar1; }",
    ),
    (
        "PAIR_CALL",
        "{ undefined4 local_14; undefined4 local_10 [N]; local_14 = *param_1; local_10[N] = param_1[N]; F(local_10,&local_14); return; }",
    ),
]


def cited():
    s = set()
    for p in ["src/**/*.[chm]", "src/**/*.cpp", "tests/*", "docs/*.md"]:
        for f in glob.glob(os.path.join(root, p), recursive=True):
            if f.endswith("function_classes.md") or f.endswith("RShapeTable.c"):
                continue
            s |= set(re.findall(r"FUN_([0-9a-f]{8})", open(f, errors="ignore").read()))
    return s


def num(t):
    v = int(t, 16) if t.lower().startswith("0x") else int(t)
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v >= 1 << 31 else v


done = cited()
fam = {n: t for n, t in FAMILIES}
members = defaultdict(list)
for f in sorted(glob.glob(D + "FUN_*.c")):
    a = os.path.basename(f)[4:12]
    if a in done:
        continue
    t = re.sub(r"/\*.*?\*/", "", open(f, errors="ignore").read(), flags=re.S)
    sig, _, rest = t.partition("{")
    body = "{ " + " ".join(rest.split())
    callees = re.findall(r"FUN_([0-9a-f]{8})", body.replace("FUN_" + a, ""))
    norm = re.sub(r"FUN_[0-9a-f]{8}", "F", body)
    nums = re.findall(r"(?<![\w])(0x[0-9a-f]+|-?\d+)(?![\w])", norm)
    norm = re.sub(r"(?<![\w])(?:0x[0-9a-f]+|\d+)(?![\w])", "N", norm)
    for name, text in FAMILIES:
        if norm == text:
            members[name].append((a, [num(x) for x in nums], [int(c, 16) for c in callees]))
            break
out = [
    "/* Generated by tools/gen_shapes.py: members of the shape families (see RShapes.h). */",
    '#include "RShapes.h"',
    "",
]
names = [n for n, _ in FAMILIES]
for n in names:
    out.append("const RShapeMember kRShape_%s[] = {" % n)
    for a, nums, calls in members[n]:
        ns = (nums + [0] * 10)[:10]
        cs = (calls + [0] * 4)[:4]
        out.append(
            "    {0x%s, {%s}, {0x%x, 0x%x, 0x%x, 0x%x}}, /* FUN_%s */"
            % (a, ", ".join(str(x) for x in ns), cs[0], cs[1], cs[2], cs[3], a)
        )
    out.append("};")
    out.append("const unsigned kRShapeCount_%s = %d;" % (n, len(members[n])))
out.append("")
open(os.path.join(root, "src/Engine/RShapeTable.c"), "w").write("\n".join(out))
open(os.path.join(root, "src/Engine/RShapeNames.inc"), "w").write("\n".join("RSHAPE(%s)" % n for n in names) + "\n")
print({n: len(members[n]) for n in names}, sum(len(v) for v in members.values()))
