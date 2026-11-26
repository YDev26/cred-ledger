// 字节级跨块秘密替换器：每个响应创建一份闭包，Buffer 避免破坏 UTF-8 多字节序列。
// 输入 values 去空、去重并按长模式优先；输出以固定标记替换匹配片段，不把编码视为加密。
// 返回函数需在 EOF 时以 final=true 冲刷尾部；闭包拥有 pending，不可在多个响应间共享。
// 按字节匹配跨块模式；不对每块单独 UTF-8 解码，以免分块切断字符。
// values 为要屏蔽的字符串；每次调用返回当前已可安全输出的字节，可能暂时为空。
export function responseRedactor(values) {
  const patterns=[...new Set(values.filter(Boolean))].map(value=>Buffer.from(value)).sort((a,b)=>b.length-a.length);
// 保留最长模式长度减一的尾部，下一块到达时仍能识别横跨分块边界的秘密。
  const keep=patterns.length?patterns[0].length-1:0;
  let pending=Buffer.alloc(0);
  return (chunk=Buffer.alloc(0),final=false)=>{
    pending=Buffer.concat([pending,chunk]);const output=[];let cursor=0,start=0;
    while(cursor<pending.length&&(final||pending.length-cursor>keep)){
// 最长模式先匹配，避免短模式替换后残留长模式的其余敏感字节。
      const matched=patterns.find(pattern=>pending.subarray(cursor,cursor+pattern.length).equals(pattern));
      if(matched){if(cursor>start)output.push(pending.subarray(start,cursor));output.push(Buffer.from('[redacted]'));cursor+=matched.length;start=cursor;}
      else ++cursor;
    }
    if(cursor>start)output.push(pending.subarray(start,cursor));
    pending=Buffer.from(pending.subarray(cursor));return Buffer.concat(output);
  };
}
