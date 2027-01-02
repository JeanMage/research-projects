The SME network on the image was configured exclusively through the 4 YAML scripts included, in 4 distinct steps/scripts:

1. sme.clab.yml: Hardware inventory and configuration of open-source device-sims
2. vlan-setup.yml: creation and separation of network vlans, according to the logical network layout
3. routing-setup.yml: configuration of L3 (OSPF and static routes on servers)
4. dhcp-acl.yml: DHCP for users and basic ACLs restricting server access as necessary
5. More DNS configuration to follow, currently wip.