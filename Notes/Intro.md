## What exactly is LLD?
> *Scalability, Maintainability and Reusability*  

It stands for Low-Level Design. It involves the actual archtiecture defining how the data will flow and how it will be processed.
## Three Pillars
* **Scalability** : When the application gains users, the code should not crush under heavy load of requests 
* **Maintainability** : The code should be easily debuggable and adding new features should not disrupt the previous correctly implemented features
* **Reusability** :  Plug and Play model, the code should not be tightly coupled , it should be modular , to easily extend/integrate new methods 
In **DSA**, we design a specific problem using appropriate data structures and algorithms
But LLD involves other parts of a particular application beside DSA, such as :
1. `Entities & Relationships`: What are the core nouns of the system? (e.g., User, Account, Transaction). What data structures hold them, and what does the exact database schema look like?
2. `Interfaces & Contracts`: How do different components in your codebase talk to each other without becoming permanently tangled?
3. `Concurrency & State`: How does this specific component behave under load? This involves determining where to place your read/write mutexes, how to manage worker pools, and how to enforce lock ordering to guarantee zero deadlocks across 500 parallel routines.
4. `Design Patterns`: What proven, repeatable templates can solve the problem in front of you? (e.g., using a Strategy Pattern to hot-swap different parsing algorithms, or a Factory Pattern to spawn different database connections).
5. `Failure Isolation`: If a specific parser or validation trigger fails, how do you ensure it throws a clean error instead of crashing the entire application?

>On the other hand, **HLD** defines the overall communication between different services which inside comprises **LLDs**

## What is not LLD?
HLD : High level Design
* tech stack to be used
* type of database(sql or nosql)
* Server scaling?
* Cost optimization

> *if DSA is brain of an application then LLD is the skeleton*
