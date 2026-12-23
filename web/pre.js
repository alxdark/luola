// Settings live in ~/.luola, which is kept in the browser's IndexedDB.
Module.preRun = [].concat(Module.preRun || [], () => {
  const dir = '/home/web_user/.luola';
  FS.mkdir(dir);
  FS.mount(IDBFS, { autoPersist: true }, dir);
  addRunDependency('settings');
  FS.syncfs(true, err => {
    if (err) console.warn('Settings will not be saved:', err);
    removeRunDependency('settings');
  });
});
