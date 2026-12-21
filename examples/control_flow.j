.class public control_flow
.super java/lang/Object

.method public static main([Ljava/lang/String;)V
    .limit stack 2
    .limit locals 9
    iconst_0
    istore 1
    ldc 1
    istore 1
    iload 1
    ldc 0
    if_icmpgt True2
    iconst_0
    goto Join2
True2:
    iconst_1
Join2:
    istore 4
    iload 4
    ifne Next3
    goto_w L0
Next3:
    iconst_0
    istore 2
    ldc 2
    istore 2
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 2
    invokevirtual java/io/PrintStream/println(I)V
    goto_w L1
L0:
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
L1:
L2:
    iload 1
    ldc 1
    iadd
    istore 5
    iload 5
    istore 1
    ldc 3
    iload 1
    if_icmpgt True14
    iconst_0
    goto Join14
True14:
    iconst_1
Join14:
    istore 6
    iload 6
    ifeq Next15
    goto_w L2
Next15:
    iconst_0
    istore 3
    ldc 0
    istore 3
L3:
    ldc 3
    iload 3
    if_icmpgt True19
    iconst_0
    goto Join19
True19:
    iconst_1
Join19:
    istore 7
    iload 7
    ifne Next20
    goto_w L4
Next20:
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 3
    invokevirtual java/io/PrintStream/println(I)V
    iload 3
    ldc 1
    iadd
    istore 8
    iload 8
    istore 3
    goto_w L3
L4:
    getstatic java/lang/System/out Ljava/io/PrintStream;
    iload 1
    invokevirtual java/io/PrintStream/println(I)V
    return
.end method
