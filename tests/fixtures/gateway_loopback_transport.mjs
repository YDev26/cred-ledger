// 仅供 Node --import 的测试预载，替换本子进程 https.request 到测试拥有的 HTTP 回环上游。
// 只允许 synthetic.invalid 目标；生产 Gateway 不导入此文件，测试也不验证 TLS 握手/证书。
// 调用者必须把 CRED_TEST_UPSTREAM 设为自身回环服务并负责关闭它；该环境值不是产品路由配置。
// Test-only preload: replace HTTPS sockets with a synthetic loopback upstream.
// Production Gateway never imports this file or offers an insecure TLS flag.
import https from 'node:https';
import http from 'node:http';
// 保留方法/头/回调及目标 path/query，但目的地由夹具环境注入；因此不能把本测试称作真实 HTTPS 验收。
https.request=(url,options,callback)=>{
  if(url.hostname!=='synthetic.invalid')throw Error('test_external_network_blocked');
  return http.request(new URL(url.pathname+url.search,process.env.CRED_TEST_UPSTREAM),options,callback);
};
