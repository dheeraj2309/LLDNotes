## Why UML
to represent the idea of the application flow intuitively 
## Types of uml
* Structural (static) - structure of the components -> we will study class diagram
* Behavioural  - how the components of the application interact with each other  -> sequence diagram
> *There are 7 structural and 7 behavioural UML diagrams. But we will study only 2. These cover 99% of cases, rest are very specific to the use case*

## Class Diagram (Type of Structural) (Very important)
This is basically a representation of all the code , how the objects are modelled into classes what data each class holds and which are coupled , to overall show blueprint of the code

### Class Structure

![Class Diagram](assets\classDiagram.png)
Denotions:  
(-) -> private  
(#) -> protected  
(+) -> public  
(~) -> package default  

Interfaces are marked <<interface>>, and abstract class names are in italics or <<abstract>> over the diagram.

### Association / Connection

Associations are to two types:
* Class Associations -> Inheritance (is-a relation)
* Object Associations -> Simple Association, Aggregation, Composition (has-a relationship)



