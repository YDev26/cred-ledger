// 模型标识的纯谓词：只接受 1..160 个可打印 ASCII 字符，并排除查询/通配歧义符号。
// 在写入审计或进行模型匹配前调用；返回 true 只证明字符串形式，不证明模型存在或已获授权。
// 与 pipeline/L1-Core/L1-ModelPolicy.h 的模型词法保持一致，先验证再赋给审计字段。
export const validModelId = model => typeof model === 'string' &&
  /^[\x21-\x7e]{1,160}$/.test(model) && !/[?=&*]/.test(model);
