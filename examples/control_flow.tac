decl int x@0
x@0 = 1
t0 = x@0 > 0
ifFalse t0 goto L0
decl int x@1
x@1 = 2
print x@1
goto L1
L0:
print x@0
L1:
L2:
t1 = x@0 + 1
x@0 = t1
t2 = 3 > x@0
if t2 goto L2
decl int i@2
i@2 = 0
L3:
t3 = 3 > i@2
ifFalse t3 goto L4
print i@2
t4 = i@2 + 1
i@2 = t4
goto L3
L4:
print x@0
