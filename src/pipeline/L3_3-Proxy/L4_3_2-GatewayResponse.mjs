// Node 上游响应的流式转发与秘密脱敏；给入口返回可注册到 request 的响应回调。
// 只转发筛选后的 Content-Type 和禁缓存头，body 逐块脱敏后写客户端，不缓冲完整响应。
// 等待 drain 处理背压，结束时冲刷脱敏尾部；任一侧失败销毁双边流，不能追加伪成功响应。
import { responseRedactor } from "./L4_3_2-GatewayResponseRedactor.mjs";
// 闭包持有本次 credential/auth 和 res；生命周期随上游响应结束，不适合跨请求复用。
export function createResponseHandler(res, route, credential, model, method, started, upstreamUrl, directSecret, auth, appendAudit, maxResponseBytes) {
  // 缺省 4 MiB、最大 16 MiB；预算统计原始上游字节，脱敏不能扩大可接受的输入。
  const cap = Math.min(Number.isSafeInteger(maxResponseBytes) && maxResponseBytes > 0 ? maxResponseBytes : 4 * 1024 * 1024, 16 * 1024 * 1024);
  const onUpstreamResponse = async (upstreamRes) => {
// direct 拦截原值及 URL/form/basic 编码；proxy 不持有上游真实 secret，脱敏责任在桥接端。
    const authValues=route.mode === 'proxy' ? [] : [directSecret, encodeURIComponent(directSecret),
      new URLSearchParams({key:directSecret}).toString().slice(4),
      auth.model === 'basic' ? Buffer.from(`${credential.username || ''}:${directSecret}`).toString('base64') : ''];
    res.writeHead(upstreamRes.statusCode || 502, {
      "Content-Type": responseRedactor(authValues)(Buffer.from(upstreamRes.headers["content-type"] || "application/json"),true).toString(),
      "Cache-Control": "no-store",
    });
    const redact=responseRedactor(authValues);
// res.write=false 不是失败，而是缓冲已满；等 drain 后再消费下一块，close/error 则拒绝。
    const write=chunk=>new Promise((resolve,reject)=>{
      if(res.destroyed){reject(new Error('client_closed'));return;}
      if(!chunk.length||res.write(chunk)){resolve();return;}
      const cleanup=()=>{res.off('drain',drain);res.off('close',closed);res.off('error',closed);};
      const drain=()=>{cleanup();resolve();},closed=()=>{cleanup();reject(new Error('client_closed'));};
      res.once('drain',drain);res.once('close',closed);res.once('error',closed);
    });
    let bytes = 0, failureCode = "stream_aborted";
    try {
// 统计原始上游字节；redactor 内部保留跨块尾部，最后 final=true 才可发送 end。
      for await (const chunk of upstreamRes) {
        if (chunk.length > cap - bytes) {failureCode = "response_too_large";throw new Error(failureCode);}
        bytes+=chunk.length;await write(redact(chunk));
      }
      await write(redact(Buffer.alloc(0),true));
      res.end();
      appendAudit({
        ts: new Date().toISOString(), action: "gateway_http", route: route.name,
        service_id: route.service_id, credential_id: route.credential_id,
        subject_id: route.subject_id, binding_id: route.binding_id, model,
        result: "ok", status: upstreamRes.statusCode || 0, method,
        path: upstreamUrl.pathname, bytes,
        duration_ms: Date.now() - started,
      });
    } catch {
      // 响应头可能已发出：终止流，不冲刷脱敏尾部，也不伪造完整成功。
      res.destroy(); upstreamRes.destroy();
      appendAudit({ts: new Date().toISOString(), action: "gateway_http", route: route.name,
        service_id: route.service_id, credential_id: route.credential_id,
        subject_id: route.subject_id, binding_id: route.binding_id, model,
        result: "error", status: upstreamRes.statusCode || 0, method,
        path: upstreamUrl.pathname, bytes, duration_ms: Date.now() - started, note: failureCode});
    }
  };

return onUpstreamResponse;
}
