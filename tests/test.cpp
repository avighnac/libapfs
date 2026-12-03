#include "libapfs/types/constants.hpp"
#include "libapfs/types/typedefs.hpp"
#include "libapfs/util.hpp"
#include <algorithm>
#include <iostream>
#include <libapfs/apfs.hpp>
#include <sstream>
#include <string>
#include <vector>

using namespace apfs;

int main() {
  partition part("/root/code/libapfs/build/apfs-fixture.img");
  volume vol = part.volumes[0];

  auto convert = [&](const oid_t &oid) { return vol.get_paddr(oid); };
  
  std::vector<bytes_t> keys;
  bool flag = false;

  auto comp = [&](const bytes_t &key) {
    return std::lower_bound(keys.begin(), keys.end(), key, compare_j_key_t) - keys.begin();
  };

  auto dfs1 = [&](auto &&self, decltype(vol.filesystem) fs, int dep) {
    auto translate = [&](oid_t oid) -> paddr_t {
      if (fs.node.btn_flags & BTREE_PHYSICAL) {
        return oid;
      }
      return convert(oid);
    };  
    if (flag) {
      std::cout << std::string(dep, ' ')
                << (fs.is_leaf() ? "leaf" : "internal")
                << '\n';
      
      for (auto &kv : fs.key_values) {
        std::cout << std::string(dep, ' ') << comp(kv.key) << '\n';    
      }
    }
    if (fs.is_leaf()) {
      for (auto &kv : fs.key_values) {
        if (!flag) {
          keys.push_back(kv.key);
        }
      }
      return;
    }
    for (auto &kv : fs.key_values) {
      paddr_t addr = translate(cast<btn_index_node_val_t>(kv.val).binv_child_oid);
      auto ch = vol.reader.read_btree<j_key_t>(addr, compare_j_key_t);
      self(self, ch, dep + 1);
    }
  };
  dfs1(dfs1, vol.filesystem, 1);

  sort(keys.begin(), keys.end(), [&](const bytes_t &a, const bytes_t &b) {
    return compare_j_key_t(a, b);
  });
  keys.erase(unique(keys.begin(), keys.end()), keys.end());

  flag = true;
  dfs1(dfs1, vol.filesystem, 1);
}