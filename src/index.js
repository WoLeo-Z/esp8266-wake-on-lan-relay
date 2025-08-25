export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    const pathname = url.pathname;

    // Get COUNTER ID in Durable Object
    const id = env.COUNTER.idFromName("COUNTER");
    const obj = env.COUNTER.get(id);

    if (pathname === "/count") {
      return await obj.fetch("http://dummy/count");
    } else if (pathname === "/trigger") {
      return await obj.fetch("http://dummy/trigger");
    } else if (pathname === "/reset") {
      return await obj.fetch("http://dummy/reset");
    } else {
      return new Response("Not Found", { status: 404 });
    }
  },
};

// Durable Object Class
export class Counter {
  constructor(state, env) {
    this.state = state;
    this.env = env;
    this.count = 0;
  }

  async fetch(request) {
    const url = new URL(request.url);
    const pathname = url.pathname;

    if (this.count === 0) {
      // Restore count from Durable Object
      let stored = await this.state.storage.get("count");
      this.count = stored || 0;
    }

    if (pathname === "/count") {
      return new Response(this.count.toString(), {
        headers: { "Content-Type": "text/plain" },
      });
    } else if (pathname === "/trigger") {
      this.count += 1;
      // Save to Durable Object
      await this.state.storage.put("count", this.count);
      return new Response("ok, " + this.count.toString(), {
        headers: { "Content-Type": "text/plain" },
      });
    } else if (pathname === "/reset") {
      this.count = 0;
      // Save to Durable Object
      await this.state.storage.put("count", this.count);
      return new Response("ok, " + this.count.toString(), {
        headers: { "Content-Type": "text/plain" },
      });
    }
  }
}
