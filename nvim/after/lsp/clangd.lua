-- See after/lsp/lua_ls.lua for why server config lives here.
-- nvim-lspconfig provides clangd's filetypes and root_markers, so only the
-- flags are restated. cmd is replaced wholesale, so it lists every argument.
return {
  cmd = {
    "clangd",
    "--background-index",
    "--clang-tidy",
    "--header-insertion=iwyu",
  },
}
