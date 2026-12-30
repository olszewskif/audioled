export const startPolling = (callback, intervalMs = 20) => {
    let running = true;

    const loop = async () => {
        try {
            const res = await fetch("http://localhost:8080/api/live/audio");
            callback(await res.json());
        }
        catch(err) {
            console.error(err);
        }
        await new Promise(r => setTimeout(r, intervalMs));
    }

    loop();
    return () => { running = false; };
}