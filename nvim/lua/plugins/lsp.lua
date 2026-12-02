return {
  {
    "neovim/nvim-lspconfig",
    -- nothing requires nvim-lspconfig, so load it at startup: it supplies each
    -- server's cmd, filetypes and root_markers through its lsp/*.lua runtime
    -- files, which is what vim.lsp.enable() below resolves
    event = "VeryLazy",
    dependencies = {
      -- Automatically install language servers into stdpath
      { "williamboman/mason.nvim", opts = {} },
      "williamboman/mason-lspconfig.nvim",
    },
    config = function()
      require("mason-lspconfig").setup({
        ensure_installed = { "clangd", "lua_ls", "texlab" },
      })

      -- What each server is configured with lives in after/lsp/<name>.lua, not
      -- in a vim.lsp.config() call here. mason-lspconfig enables the servers it
      -- installs, and enabling caches the resolved config, so a vim.lsp.config
      -- call could be dropped on the floor depending on load order. after/ files
      -- cannot be missed: they are part of how the config gets resolved.
      vim.lsp.enable({ "lua_ls", "clangd", "texlab" })
    end,
  },
}
