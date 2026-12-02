return {
  {
    "folke/which-key.nvim",
    event = "VeryLazy",
    opts = {
      preset = "helix",
      delay = 500,
      -- Group labels only, the keymaps themselves live with their plugins.
      spec = {
        { "<leader>c", group = "Code" },
        { "<leader>f", group = "Find" },
        { "<leader>h", group = "Git Hunk" },
        { "<leader>t", group = "Toggle" },
        { "gr", group = "LSP" },
        { "[", group = "Previous" },
        { "]", group = "Next" },
      },
    },
  },
}
