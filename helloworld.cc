#include <string>
#include <memory>
#include <iostream>
#include <utility>

using namespace std;

struct Resource {
    string name;

    Resource(string n) : name(move(n)) {
        cout << "  [+] Resource '" << name << "' allocated on the heap.\n";
    }

    ~Resource() {
        cout << "  [-] Resource '" << name << "' automatically destroyed.\n";
    }

    void use() const {
        cout << "  [*] Using Resource '" << name << "'.\n";
    }
};

int main() {
    cout << "=== 1. unique_ptr (Exclusive Ownership) ===\n";
    {
        // Allocates on the heap; cannot be copied, only moved
        unique_ptr<Resource> u1 = make_unique<Resource>("UniqueRes");
        u1->use();

        // Transfer ownership to u2 using move
        unique_ptr<Resource> u2 = move(u1);
        if (!u1) {
            cout << "  [i] u1 is now nullptr after move.\n";
        }
        u2->use();
    } // u2 goes out of scope here; Resource is automatically freed!

    cout << "\n=== 2. shared_ptr & weak_ptr (Shared & Non-Owning) ===\n";
    weak_ptr<Resource> weakObserver;

    {
        // Reference count starts at 1
        shared_ptr<Resource> s1 = make_shared<Resource>("SharedRes");
        cout << "  [i] Ref count after s1 creation: " << s1.use_count() << "\n";

        // Bind a weak_ptr to observe the resource without increasing ref count
        weakObserver = s1;
        cout << "  [i] Ref count after weak_ptr bind: " << s1.use_count() << "\n";

        {
            // Copying s1 into s2 increments the reference count to 2
            shared_ptr<Resource> s2 = s1;
            cout << "  [i] Ref count inside inner scope (s1 + s2): " << s1.use_count() << "\n";

            // Safely access the object through weak_ptr using .lock()
            if (shared_ptr<Resource> locked = weakObserver.lock()) {
                locked->use();
            }
        } // s2 goes out of scope; ref count drops back to 1 (not destroyed yet)

        cout << "  [i] Ref count after inner scope ends: " << s1.use_count() << "\n";
    } // s1 goes out of scope; ref count hits 0, Resource is destroyed!

    // Check weak_ptr after all shared_ptrs are gone
    if (weakObserver.expired()) {
        cout << "  [i] weakObserver confirms 'SharedRes' has been freed.\n";
    }


    string inp = "";
    while(getline(cin, inp)){
      if(inp == "quit NOW"){
        break;
      }
      cout << inp << endl;
    }

    return 0;
}