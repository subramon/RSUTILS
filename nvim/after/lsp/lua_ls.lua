-- Neovim resolves a server's config by loading lsp/<name>.lua from every
-- runtimepath entry, and after/ entries load last, so this table wins over
-- nvim-lspconfig's own lsp/lua_ls.lua.
--
-- The file has to live here instead of being a vim.lsp.config() call in
-- lua/plugins/lsp.lua: mason-lspconfig enables servers itself, and enabling
-- caches the resolved config, so anything applied afterwards is read by nobody.
-- That is how lua_ls ended up running with nothing but nvim-lspconfig's
-- defaults, no knowledge of Neovim, and every `vim.` use flagged as unknown.
return {
  -- A flat list, deliberately not nvim-lspconfig's nested one. Nested groups
  -- only match when every marker in a group shares a directory, so a lua file
  -- inside a project that itself sits inside another repository resolves to
  -- the outer root: editing .verify/repo/main.lua gave a workspace of the
  -- config directory instead of the project, and lua_ls then scanned all of
  -- it. The flat form takes the nearest marker, which is what you want.
  root_markers = {
    ".luarc.json",
    ".luarc.jsonc",
    ".emmyrc.json",
    ".luacheckrc",
    ".stylua.toml",
    "stylua.toml",
    "selene.toml",
    "selene.yml",
    ".git",
  },
  settings = {
    Lua = {
      runtime = {
        version = "LuaJIT",
        -- "Auto" pulls in definitions for unrelated runtimes, which in a Neovim
        -- config only means noise: lua_ls scanned its bundled 2.5 MB
        -- UnityEngine.lua and blocked the screen with a "Too large file" prompt.
        thirdParty = "Disable",
      },
      workspace = {
        checkThirdParty = false,
        -- $VIMRUNTIME/lua/vim/_meta holds generated annotations for the whole
        -- API: the vim global plus the signature and docs of every function.
        -- This is what makes `vim` a known symbol instead of an undefined
        -- global. Keep it to that one directory. The runtimepath also carries
        -- this config and every plugin checkout, and handing all of it to
        -- lua_ls is what trips the "More than 100000 files have been scanned"
        -- warning, with the config directory itself as the scanned dir.
        library = { vim.env.VIMRUNTIME },
        -- Opening the config itself as a project is normal work, and the scan
        -- that follows counts .git object files. Ignoring .git keeps that count
        -- down to the lua that is actually there.
        ignoreDir = { ".git" },
      },
      telemetry = { enable = false },
    },
  },
}
