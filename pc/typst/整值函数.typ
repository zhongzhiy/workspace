#set text(
  font:("Times New Roman", "Noto Serif CJK SC"),
)
#show math.equation: set text(font: ("New Computer Modern Math", "Noto Serif CJK SC"))

== 整值函数的应用

1. $ 2^{m-1} lt n lt.eq 2^m => n$ 的二进制长度为 $ m =  cases(floor(lg(n)) + 1 " if" n gt 0, ceil(lg(n + 1)) " if" n gt.eq 0,) $
2. $ floor(sqrt(floor.(x))) , "if " x gt.eq 0$
3. $ alpha, beta in RR, "区间中整数的个数有: "$
  1. $[alpha, beta], "包含整数" floor(beta) - ceil(alpha) + 1$
  2. $[alpha, beta), "包含整数" ceil(beta) - ceil(alpha)$
  1. $(alpha, beta], "包含整数" floor(beta) - floor(alpha)$
  1. $(alpha, beta), "包含整数" ceil(beta) - floor(alpha) - 1$
