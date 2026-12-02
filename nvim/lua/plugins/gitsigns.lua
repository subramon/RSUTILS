return {
  {
    "lewis6991/gitsigns.nvim",
    config = function()
      local map = vim.keymap.set

      -- Hunk maps are buffer local, so they belong in on_attach rather than
      -- the global keymap section.
      require("gitsigns").setup({
        signs = {
          add = { text = "┃" },
          change = { text = "┃" },
          delete = { text = "_" },
          topdelete = { text = "‾" },
          changedelete = { text = "~" },
        },
        on_attach = function(bufnr)
          local gs = require("gitsigns")

          local function bmap(mode, lhs, rhs, opts)
            opts = opts or {}
            opts.buffer = bufnr
            map(mode, lhs, rhs, opts)
          end

          bmap("n", "]c", function()
            if vim.wo.diff then
              vim.cmd.normal({ "]c", bang = true })
            else
              gs.nav_hunk("next")
            end
          end, { desc = "Next hunk" })

          bmap("n", "[c", function()
            if vim.wo.diff then
              vim.cmd.normal({ "[c", bang = true })
            else
              gs.nav_hunk("prev")
            end
          end, { desc = "Previous hunk" })

          bmap("n", "<leader>hs", gs.stage_hunk, { desc = "Stage hunk" })
          bmap("n", "<leader>hr", gs.reset_hunk, { desc = "Reset hunk" })
          bmap("v", "<leader>hs", function()
            gs.stage_hunk({ vim.fn.line("."), vim.fn.line("v") })
          end, { desc = "Stage selected lines" })
          bmap("v", "<leader>hr", function()
            gs.reset_hunk({ vim.fn.line("."), vim.fn.line("v") })
          end, { desc = "Reset selected lines" })

          bmap("n", "<leader>hS", gs.stage_buffer, { desc = "Stage buffer" })
          bmap("n", "<leader>hR", gs.reset_buffer, { desc = "Reset buffer" })
          bmap("n", "<leader>hp", gs.preview_hunk, { desc = "Preview hunk" })
          bmap("n", "<leader>hb", function()
            gs.blame_line({ full = true })
          end, { desc = "Blame line" })
          bmap("n", "<leader>hd", gs.diffthis, { desc = "Diff this file" })
          bmap("n", "<leader>hQ", function()
            gs.setqflist("all")
          end, { desc = "Quickfix all hunks" })
          bmap("n", "<leader>hq", gs.setqflist, { desc = "Quickfix buffer hunks" })

          bmap("n", "<leader>tb", gs.toggle_current_line_blame, { desc = "Toggle line blame" })
          bmap("n", "<leader>tw", gs.toggle_word_diff, { desc = "Toggle word diff" })

          bmap({ "o", "x" }, "ih", gs.select_hunk, { desc = "Select hunk" })
        end,
      })
    end,
  },
}
