-- See after/lsp/lua_ls.lua for why server config lives here.
return {
  settings = {
    texlab = {
      chktex = {
        onOpenAndSave = true,
        onEdit = true,
      },
      diagnosticsDelay = 300,
    },
  },
}
